#ifndef WHISPER_NODE_H
#define WHISPER_NODE_H
#define WHISPER_NODE_API

#include <node_api.h>

napi_value init(napi_env env, napi_value exports);

WHISPER_NODE_API napi_value whisper_init_from_file_node(napi_env env, napi_callback_info info);

WHISPER_NODE_API napi_value whisper_lang_id_node(napi_env env, napi_callback_info info);
WHISPER_NODE_API napi_value whisper_lang_str_node(napi_env env, napi_callback_info info);

#endif

