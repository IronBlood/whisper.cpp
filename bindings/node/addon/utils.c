#include <string.h>
#include "whisper.h"
#include "addon.h"
#include "error.h"

WHISPER_NODE_API napi_value whisper_lang_id_node(napi_env env, napi_callback_info info) {
	napi_status status;
	size_t argc = 1;
	napi_value argv[1];
	char buf[64];
	size_t buf_copied;
	int id;

	status = napi_get_cb_info(env, info, &argc, argv, NULL, NULL);
	if (status != napi_ok) {
		napi_throw_error(env, NULL, ERROR_NAPI_PARSE_ARGS);
	}

	memset(buf, 0, sizeof(buf));
	status = napi_get_value_string_utf8(env, argv[0], buf, sizeof(buf), &buf_copied);
	if (status != napi_ok) {
		napi_throw_error(env, NULL, ERROR_NAPI_PARAM_STRING);
	}

	id = whisper_lang_id(buf);

	napi_value n_id;
	status = napi_create_int32(env, id, &n_id);
	if (status != napi_ok) {
		napi_throw_error(env, NULL, ERROR_NAPI_RETURN_INT);
	}

	return n_id;
}

WHISPER_NODE_API napi_value whisper_lang_str_node(napi_env env, napi_callback_info info) {
	napi_status status;
	size_t argc = 1;
	napi_value argv[1];
	int id;

	status = napi_get_cb_info(env, info, &argc, argv, NULL, NULL);
	if (status != napi_ok) {
		napi_throw_error(env, NULL, ERROR_NAPI_PARSE_ARGS);
	}

	status = napi_get_value_int32(env, argv[0], &id);
	if (status != napi_ok) {
		napi_throw_error(env, NULL, ERROR_NAPI_PARAM_INT);
	}

	const char* lang_str = whisper_lang_str(id);

	napi_value n_lang_str;

	status = (lang_str == NULL)
		? napi_get_null(env, &n_lang_str)
		: napi_create_string_utf8(env, lang_str, NAPI_AUTO_LENGTH, &n_lang_str);
	if (status != napi_ok) {
		napi_throw_error(env, NULL, ERROR_NAPI_RETURN_STRING);
	}

	return n_lang_str;
}

