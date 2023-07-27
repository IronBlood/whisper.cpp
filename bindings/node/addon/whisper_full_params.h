#ifndef WHISPER_FULL_PARAM_H
#define WHISPER_FULL_PARAM_H
#include <node_api.h>

extern const napi_type_tag whisper_full_params_type_tag;

struct whisper_full_params_node_wrapper {
	struct whisper_full_params* params;
	napi_ref                    wrapper_;
};

#endif

