#include <stdlib.h>
#include <string.h>
#include "whisper.h"
#include "addon.h"
#include "error.h"

// uuidgen | sed -r -e 's/-//g' -e 's/(.{16})(.*)/0x\1, 0x\2/'
static const napi_type_tag whisper_full_params_type_tag = {
	0x03c22d9d4c8d472f, 0x87b1cb392c00e0f1
};

struct whisper_full_params_node_wrapper {
	struct whisper_full_params* params;
	napi_ref                    wrapper_;
};

void whisper_full_params_destructor(napi_env env, void* finalize_data, void* finalize_hint) {
	(void) finalize_hint;
	struct whisper_full_params_node_wrapper* params_wrapper = (struct whisper_full_params_node_wrapper*) finalize_data;
	whisper_free_params(params_wrapper->params);
	napi_delete_reference(env, params_wrapper->wrapper_);
	free(params_wrapper);
}

static napi_value params_strategy_getter(napi_env env, napi_callback_info info) {
	size_t argc = 0;
	struct whisper_full_params* params = NULL;

	if (napi_ok != napi_get_cb_info(env, info, &argc, NULL, NULL, (void **) &params) || argc != 0 || params == NULL) {
		napi_throw_error(env, NULL, ERROR_NAPI_PARSE_ARGS);
	}

	napi_value strategy;
	if (napi_ok != napi_create_int32(env, params->strategy, &strategy)) {
		napi_throw_error(env, NULL, ERROR_NAPI_RETURN_INT);
	}

	return strategy;
}

napi_value whisper_full_default_params_node(napi_env env, napi_callback_info info) {
	size_t argc = 1;
	napi_value argv[1];
	int strategy_value;
	struct whisper_full_params_node_wrapper* params_wrapper;

	if (napi_ok != napi_get_cb_info(env, info, &argc, argv, NULL, NULL)) {
		napi_throw_error(env, NULL, ERROR_NAPI_PARSE_ARGS);
	}

	if (napi_ok != napi_get_value_int32(env, argv[0], &strategy_value)) {
		napi_throw_error(env, NULL, ERROR_NAPI_PARAM_INT);
	}

	params_wrapper = (struct whisper_full_params_node_wrapper*) malloc(sizeof(*params_wrapper));
	if (params_wrapper == NULL) {
		napi_throw_error(env, NULL, ERROR_WHISPER_INIT_PARAMS);
	}

	memset(params_wrapper, 0, sizeof(*params_wrapper));

	// magic number, assuming WHISPER_SAMPLING_GREEDY == 0
	enum whisper_sampling_strategy strategy = (strategy_value == 0)
		? WHISPER_SAMPLING_GREEDY
		: WHISPER_SAMPLING_BEAM_SEARCH;
	params_wrapper->params = whisper_full_default_params_by_ref(strategy);
	if (params_wrapper->params == NULL) {
		free(params_wrapper);
		napi_throw_error(env, NULL, ERROR_WHISPER_INIT_PARAMS);
	}

	napi_value obj;
	if (napi_ok != napi_create_object(env, &obj)) {
		whisper_free_params(params_wrapper->params);
		free(params_wrapper);
		napi_throw_error(env, NULL, ERROR_NAPI_RETURN_OBJECT);
	}

	if (napi_ok != napi_wrap(env, obj, params_wrapper, whisper_full_params_destructor, NULL, &params_wrapper->wrapper_)) {
		whisper_free_params(params_wrapper->params);
		free(params_wrapper);
		napi_throw_error(env, NULL, ERROR_NAPI_WRAP);
	}

	if (napi_ok != napi_type_tag_object(env, obj, &whisper_full_params_type_tag)) {
		napi_throw_error(env, NULL, ERROR_NAPI_TYPE_TAG_OBJ);
	}

	napi_property_descriptor props[] = {
		{
			.utf8name   = "strategy",
			.name       = NULL,
			.method     = NULL,
			.getter     = params_strategy_getter,
			.setter     = NULL, // TODO
			.value      = NULL,
			.attributes = napi_default,
			.data       = params_wrapper->params,
		},
	};

	if (napi_ok != napi_define_properties(env, obj, sizeof(props) / sizeof(*props), props)) {
		napi_throw_error(env, NULL, "" /* TODO */);
	}

	return obj;
}

