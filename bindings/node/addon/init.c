#include <stdio.h>
#include "addon.h"

static void init_internal(napi_env env, napi_value exports, napi_callback fn, const char *fn_name) {
	napi_status status;
	napi_value node_fn;
	char buf[64];

	status = napi_create_function(env, NULL, 0, fn, NULL, &node_fn);
	if (status != napi_ok) {
		snprintf(buf, sizeof(buf), "Unable to wrap native function %s", fn_name);
		napi_throw_error(env, NULL, buf);
	}

	status = napi_set_named_property(env, exports, fn_name, node_fn);
	if (status != napi_ok) {
		snprintf(buf, sizeof(buf), "Unable to populate %s to exports", fn_name);
		napi_throw_error(env, NULL, buf);
	}
}

napi_value init(napi_env env, napi_value exports) {
	init_internal(env, exports, whisper_init_from_file_node, "whisper_init_from_file");
	init_internal(env, exports, whisper_lang_id_node, "whisper_lang_id");
	init_internal(env, exports, whisper_lang_str_node, "whisper_lang_str");
	return exports;
}

