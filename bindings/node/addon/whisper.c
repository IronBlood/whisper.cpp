#include <stdlib.h>
#include <string.h>
#include "addon.h"
#include "error.h"
#include "whisper.h"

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

	if (napi_ok != napi_get_value_int32(env, argv[0], &idx)) {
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

