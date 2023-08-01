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

#define INIT_INTERNAL(env, exports, fn_name) \
	init_internal(env, exports, fn_name ## _node, #fn_name);

napi_value init(napi_env env, napi_value exports) {
	INIT_INTERNAL(env, exports, whisper_init_from_file);
	INIT_INTERNAL(env, exports, whisper_lang_id);
	INIT_INTERNAL(env, exports, whisper_lang_str);
	INIT_INTERNAL(env, exports, whisper_full_default_params);
	INIT_INTERNAL(env, exports, whisper_full_parallel_i16);
	INIT_INTERNAL(env, exports, whisper_full_parallel_f32);
	INIT_INTERNAL(env, exports, whisper_full_n_segments);
	INIT_INTERNAL(env, exports, whisper_full_get_segment_text);
	return exports;
}

