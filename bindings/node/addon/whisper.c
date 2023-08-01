#include <stdlib.h>
#include <string.h>
#include "addon.h"
#include "error.h"
#include "whisper.h"
#include "whisper_full_params.h"

// uuidgen | sed -r -e 's/-//g' -e 's/(.{16})(.*)/0x\1, 0x\2/'
static const napi_type_tag whisper_context_handle_type_tag = {
	0x92B85ACB09384EEA, 0xAF4302BD433A91DA
};

struct whisper_context_node_wrapper {
	struct whisper_context* ctx;
	napi_ref                wrapper_;
};

void whisper_context_destructor(napi_env env, void* finalize_data, void* finalize_hint) {
	(void) finalize_hint;
	struct whisper_context_node_wrapper* ctx_wrapper = (struct whisper_context_node_wrapper*) finalize_data;

	whisper_free(ctx_wrapper->ctx);
	napi_delete_reference(env, ctx_wrapper->wrapper_);
	free(ctx_wrapper);
}

napi_value whisper_init_from_file_node(napi_env env, napi_callback_info info) {
	napi_status status;
	size_t argc = 1;
	napi_value argv[1];

	size_t str_size = 0;

	status = napi_get_cb_info(env, info, &argc, argv, NULL, NULL);
	if (status != napi_ok) {
		napi_throw_error(env, NULL, ERROR_NAPI_PARSE_ARGS);
	}

	status = napi_get_value_string_utf8(env, argv[0], NULL, 0, &str_size);
	if (status != napi_ok) {
		napi_throw_error(env, NULL, ERROR_NAPI_PARAM_STRING_LEN);
	}

	char* buf = (char *) calloc(str_size + 1, sizeof(char));
	if (buf == NULL) {
		napi_throw_error(env, NULL, ERROR_NAPI_ALLOC_STRING);
	}

	memset(buf, 0, str_size + 1);
	status = napi_get_value_string_utf8(env, argv[0], buf, str_size + 1, &str_size);
	if (status != napi_ok) {
		free(buf);
		napi_throw_error(env, NULL, ERROR_NAPI_PARAM_STRING);
	}

	struct whisper_context* ctx = whisper_init_from_file(buf);
	free(buf);

	if (ctx == NULL) {
		napi_throw_error(env, NULL, ERROR_WHISPER_INIT_CONTEXT);
	}

	struct whisper_context_node_wrapper* ctx_wrapper = malloc(sizeof(struct whisper_context_node_wrapper));
	if (ctx_wrapper == NULL) {
		whisper_free(ctx);
		napi_throw_error(env, NULL, ERROR_WHISPER_INIT_CONTEXT);
	}
	ctx_wrapper->ctx = ctx;

	napi_value obj;
	status = napi_create_object(env, &obj);
	if (status != napi_ok) {
		whisper_free(ctx);
		free(ctx_wrapper);
		napi_throw_error(env, NULL, ERROR_NAPI_RETURN_OBJECT);
	}

	status = napi_type_tag_object(env, obj, &whisper_context_handle_type_tag);
	if (status != napi_ok) {
		whisper_free(ctx);
		free(ctx_wrapper);
		napi_throw_error(env, NULL, ERROR_NAPI_TYPE_TAG_OBJ);
	}

	status = napi_wrap(env, obj, ctx_wrapper, whisper_context_destructor, NULL, &ctx_wrapper->wrapper_);
	if (status != napi_ok) {
		whisper_free(ctx);
		free(ctx_wrapper);
		napi_throw_error(env, NULL, ERROR_NAPI_WRAP);
	}

	return obj;
}

napi_value whisper_full_n_segments_node(napi_env env, napi_callback_info info) {
	size_t argc = 1;
	napi_value argv[1];
	bool is_ctx_wrapper;
	struct whisper_context_node_wrapper* ctx_wrapper;

	if (napi_ok != napi_get_cb_info(env, info, &argc, argv, NULL, NULL)) {
		napi_throw_error(env, NULL, ERROR_NAPI_PARSE_ARGS);
	}

	if (napi_ok != napi_check_object_type_tag(env, argv[0], &whisper_context_handle_type_tag, &is_ctx_wrapper)) {
		napi_throw_error(env, NULL, ERROR_NAPI_TYPE_TAG_CHK);
	}

	if (!is_ctx_wrapper) {
		napi_throw_error(env, NULL, ERROR_NAPI_TYPE_TAG_MISMATCH);
	}

	if (napi_ok != napi_unwrap(env, argv[0], (void**) &ctx_wrapper)) {
		napi_throw_error(env, NULL, ERROR_NAPI_UNWRAP);
	}

	int count = whisper_full_n_segments(ctx_wrapper->ctx);
	napi_value n_count;
	if (napi_ok != napi_create_int32(env, count, &n_count)) {
		napi_throw_error(env, NULL, ERROR_NAPI_RETURN_INT);
	}

	return n_count;
}

napi_value whisper_full_get_segment_text_node(napi_env env, napi_callback_info info) {
	size_t argc = 2;
	napi_value argv[2];
	bool is_ctx_wrapper;
	int idx;
	struct whisper_context_node_wrapper* ctx_wrapper;

	if (napi_ok != napi_get_cb_info(env, info, &argc, argv, NULL, NULL) || argc != 2) {
		napi_throw_error(env, NULL, ERROR_NAPI_PARSE_ARGS);
	}

	if (napi_ok != napi_check_object_type_tag(env, argv[0], &whisper_context_handle_type_tag, &is_ctx_wrapper)) {
		napi_throw_error(env, NULL, ERROR_NAPI_TYPE_TAG_CHK);
	}

	if (!is_ctx_wrapper) {
		napi_throw_error(env, NULL, ERROR_NAPI_TYPE_TAG_MISMATCH);
	}

	if (napi_ok != napi_unwrap(env, argv[0], (void**) &ctx_wrapper)) {
		napi_throw_error(env, NULL, ERROR_NAPI_UNWRAP);
	}

	if (napi_ok != napi_get_value_int32(env, argv[1], &idx)) {
		napi_throw_error(env, NULL, ERROR_NAPI_PARAM_INT);
	}

	const char* text = whisper_full_get_segment_text(ctx_wrapper->ctx, idx);

	napi_value n_text;
	napi_status status = (text == NULL)
		? napi_get_null(env, &n_text)
		: napi_create_string_utf8(env, text, NAPI_AUTO_LENGTH, &n_text);
	if (status != napi_ok) {
		napi_throw_error(env, NULL, ERROR_NAPI_RETURN_STRING);
	}

	return n_text;
}

napi_value whisper_full_parallel_i16_node(napi_env env, napi_callback_info info) {
	size_t argc = 5;
	napi_value argv[5];

	bool is_ctx_wrapper;
	bool is_param_wrapper;
	bool is_typed_array;

	struct whisper_context_node_wrapper* ctx_wrapper;
	struct whisper_full_params_node_wrapper* params_wrapper;

	if (napi_ok != napi_get_cb_info(env, info, &argc, argv, NULL, NULL)) {
		napi_throw_error(env, NULL, ERROR_NAPI_PARSE_ARGS);
	}

	if (napi_ok != napi_check_object_type_tag(env, argv[0], &whisper_context_handle_type_tag, &is_ctx_wrapper)
		|| napi_ok != napi_check_object_type_tag(env, argv[1], &whisper_full_params_type_tag, &is_param_wrapper)) {
		napi_throw_error(env, NULL, ERROR_NAPI_TYPE_TAG_CHK);
	}

	if (!is_ctx_wrapper || !is_param_wrapper) {
		napi_throw_error(env, NULL, ERROR_NAPI_TYPE_TAG_MISMATCH);
	}

	if (napi_ok != napi_unwrap(env, argv[0], (void**) &ctx_wrapper)
		|| napi_ok != napi_unwrap(env, argv[1], (void**) &params_wrapper)) {
		napi_throw_error(env, NULL, ERROR_NAPI_UNWRAP);
	}

	if (napi_ok != napi_is_typedarray(env, argv[2], &is_typed_array) || !is_typed_array) {
		napi_throw_error(env, NULL, ERROR_NAPI_PARAM_TYPEDARRAY);
	}
	napi_typedarray_type tarr_type;
	size_t               tarr_length;
	napi_value           tarr_arraybuffer;
	size_t               tarr_byte_offset;

	if (napi_ok != napi_get_typedarray_info(env, argv[2], &tarr_type, &tarr_length, NULL, &tarr_arraybuffer, &tarr_byte_offset) || tarr_type != napi_int16_array) {
		napi_throw_error(env, NULL, ERROR_NAPI_PARAM_INT16ARRAY);
	}

	void* data;
	size_t byte_length;
	if (napi_ok != napi_get_arraybuffer_info(env, tarr_arraybuffer, &data, &byte_length)) {
		napi_throw_error(env, NULL, ERROR_NAPI_AB_INFO);
	}

	short int* input_data = (short int*)((uint8_t*)data + tarr_byte_offset);

	int n_channels, n_processors;
	if (napi_ok != napi_get_value_int32(env, argv[3], &n_channels) || napi_ok != napi_get_value_int32(env, argv[4], &n_processors) || n_channels < 0 || n_channels > 2) {
		napi_throw_error(env, NULL, ERROR_NAPI_PARAM_INT);
	}

	size_t pcmf32_len = tarr_length / n_channels;
	float* pcmf32 = calloc(pcmf32_len, sizeof(float));

	if (pcmf32 == NULL) {
		napi_throw_error(env, NULL, ERROR_NAPI_ALLOC_ARRAY);
	}
	if (n_channels == 1) {
		for (size_t i = 0; i < tarr_length; i++) {
			pcmf32[i] = ((float)input_data[i]) / 32768.0;
		}
	} else {
		for (size_t i = 0; i < tarr_length; i++) {
			pcmf32[i] = ((float)input_data[2*i] + (float)input_data[2*i + 1]) / 65536.0;
		}
	}

	int ret = whisper_full_parallel(ctx_wrapper->ctx, *params_wrapper->params, pcmf32, pcmf32_len, n_processors);
	free(pcmf32);

	if (ret != 0) {
		napi_throw_error(env, NULL, ERROR_WHISPER_FULL_PARALLEL);
	}

	return NULL;
}

napi_value whisper_full_parallel_f32_node(napi_env env, napi_callback_info info) {
	size_t argc = 4;
	napi_value argv[4];

	bool is_ctx_wrapper;
	bool is_param_wrapper;
	bool is_typed_array;

	struct whisper_context_node_wrapper* ctx_wrapper;
	struct whisper_full_params_node_wrapper* params_wrapper;

	if (napi_ok != napi_get_cb_info(env, info, &argc, argv, NULL, NULL)) {
		napi_throw_error(env, NULL, ERROR_NAPI_PARSE_ARGS);
	}

	if (napi_ok != napi_check_object_type_tag(env, argv[0], &whisper_context_handle_type_tag, &is_ctx_wrapper)
		|| napi_ok != napi_check_object_type_tag(env, argv[1], &whisper_full_params_type_tag, &is_param_wrapper)) {
		napi_throw_error(env, NULL, ERROR_NAPI_TYPE_TAG_CHK);
	}

	if (!is_ctx_wrapper || !is_param_wrapper) {
		napi_throw_error(env, NULL, ERROR_NAPI_TYPE_TAG_MISMATCH);
	}

	if (napi_ok != napi_unwrap(env, argv[0], (void**) &ctx_wrapper)
		|| napi_ok != napi_unwrap(env, argv[1], (void**) &params_wrapper)) {
		napi_throw_error(env, NULL, ERROR_NAPI_UNWRAP);
	}

	if (napi_ok != napi_is_typedarray(env, argv[2], &is_typed_array) || !is_typed_array) {
		napi_throw_error(env, NULL, ERROR_NAPI_PARAM_TYPEDARRAY);
	}

	napi_typedarray_type tarr_type;
	size_t               tarr_length;
	napi_value           tarr_arraybuffer;
	size_t               tarr_byte_offset;

	if (napi_ok != napi_get_typedarray_info(env, argv[2], &tarr_type, &tarr_length, NULL, &tarr_arraybuffer, &tarr_byte_offset) || tarr_type != napi_float32_array) {
		napi_throw_error(env, NULL, ERROR_NAPI_PARAM_FLOAT32ARRAY);
	}

	void* data;
	size_t byte_length;
	if (napi_ok != napi_get_arraybuffer_info(env, tarr_arraybuffer, &data, &byte_length)) {
		napi_throw_error(env, NULL, ERROR_NAPI_AB_INFO);
	}

	const float* pcmf32 = (const float*)((uint8_t*) data + tarr_byte_offset);

	int n_processors;
	if (napi_ok != napi_get_value_int32(env, argv[3], &n_processors)) {
		napi_throw_error(env, NULL, ERROR_NAPI_PARAM_INT);
	}

	int ret = whisper_full_parallel(ctx_wrapper->ctx, *params_wrapper->params, pcmf32, tarr_length, n_processors);

	if (ret != 0) {
		napi_throw_error(env, NULL, ERROR_WHISPER_FULL_PARALLEL);
	}

	return NULL;
}

