#include <string.h>
#include "whisper.h"
#include "addon.h"

WHISPER_NODE_API napi_value whisper_lang_id_node(napi_env env, napi_callback_info info) {
	napi_status status;
	size_t argc = 1;
	napi_value argv[1];
	char buf[64];
	size_t buf_copied;
	int id;

	status = napi_get_cb_info(env, info, &argc, argv, NULL, NULL);
	if (status != napi_ok) {
		napi_throw_error(env, NULL, "Failed to parse arguments");
	}

	memset(buf, 0, sizeof(buf));
	status = napi_get_value_string_utf8(env, argv[0], buf, sizeof(buf), &buf_copied);
	if (status != napi_ok) {
		napi_throw_error(env, NULL, "Failed to get string lang");
	}

	id = whisper_lang_id(buf);

	napi_value n_id;
	status = napi_create_int32(env, id, &n_id);
	if (status != napi_ok) {
		napi_throw_error(env, NULL, "Unable to create return id");
	}

	return n_id;
}

