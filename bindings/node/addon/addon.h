#ifndef WHISPER_NODE_H
#define WHISPER_NODE_H
#define WHISPER_NODE_API

#include <node_api.h>

#define WHISPER_NODE_API_WRAPPER(x) \
	napi_value x ## _node (napi_env env, napi_callback_info info)

napi_value init(napi_env env, napi_value exports);

WHISPER_NODE_API_WRAPPER(whisper_init_from_file);

WHISPER_NODE_API_WRAPPER(whisper_lang_id);
WHISPER_NODE_API_WRAPPER(whisper_lang_str);

// wrap whisper_full_default_params_by_ref in fact
WHISPER_NODE_API_WRAPPER(whisper_full_default_params);

WHISPER_NODE_API_WRAPPER(whisper_full_parallel_i16);
WHISPER_NODE_API_WRAPPER(whisper_full_parallel_f32);

WHISPER_NODE_API_WRAPPER(whisper_full_n_segments);
WHISPER_NODE_API_WRAPPER(whisper_full_get_segment_text);

#undef WHISPER_NODE_API_WRAPPER

#endif

