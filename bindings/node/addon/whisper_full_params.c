#include <stdlib.h>
#include <string.h>
#include "whisper.h"
#include "addon.h"
#include "error.h"
#include "whisper_full_params.h"

// uuidgen | sed -r -e 's/-//g' -e 's/(.{16})(.*)/0x\1, 0x\2/'
const napi_type_tag whisper_full_params_type_tag = {
	0x03c22d9d4c8d472f, 0x87b1cb392c00e0f1
};

// This macro defines a property descriptor for object params
#define PARAMS_PROPERTY(property_name) \
{\
	.utf8name   = #property_name,                     \
	.name       = NULL,                               \
	.method     = NULL,                               \
	.getter     = params_ ## property_name ## _getter,\
	.setter     = params_ ## property_name ## _setter,\
	.value      = NULL,                               \
	.attributes = napi_default_jsproperty,            \
	.data       = params_wrapper->params,             \
}

// common lines used in the beginning of property getters
#define GETTER_HEADER \
	size_t argc = 0;\
	struct whisper_full_params* params = NULL;\
	if (napi_ok != napi_get_cb_info(env, info, &argc, NULL, NULL, (void **) &params) || argc != 0 || params == NULL) {\
		napi_throw_error(env, NULL, ERROR_NAPI_PARSE_ARGS);\
	}\
	napi_value property_value;

// common lines used in the beginning of property setters
#define SETTER_HEADER \
	size_t argc = 1;\
	napi_value argv[1];\
	struct whisper_full_params* params = NULL;\
	if (napi_ok != napi_get_cb_info(env, info, &argc, argv, NULL, (void **) &params) || argc != 1 || params == NULL) {\
		napi_throw_error(env, NULL, ERROR_NAPI_PARSE_ARGS);\
	}

// This macro creates getters and setters for an int property
#define PARAMS_INT(property_name) \
static napi_value params_ ## property_name ## _getter(napi_env env, napi_callback_info info) {\
	GETTER_HEADER\
	if (napi_ok != napi_create_int32(env, params->property_name, &property_value)) {\
		napi_throw_error(env, NULL, ERROR_NAPI_RETURN_INT);\
	}\
	return property_value;\
}\
\
static napi_value params_ ## property_name ## _setter(napi_env env, napi_callback_info info) {\
	SETTER_HEADER\
	int property_value;\
	if (napi_ok != napi_get_value_int32(env, argv[0], &property_value)) {\
		napi_throw_error(env, NULL, ERROR_NAPI_PARAM_INT);\
	}\
	params->property_name = property_value;\
	return argv[0];\
}

// This macro creates getters and setters for an bool property
#define PARAMS_BOOL(property_name) \
static napi_value params_ ## property_name ## _getter(napi_env env, napi_callback_info info) {\
	GETTER_HEADER\
	if (napi_ok != napi_get_boolean(env, params->property_name, &property_value)) {\
		napi_throw_error(env, NULL, ERROR_NAPI_RETURN_BOOLEAN);\
	}\
	return property_value;\
}\
\
static napi_value params_ ## property_name ## _setter(napi_env env, napi_callback_info info) {\
	SETTER_HEADER\
	bool property_value;\
	if (napi_ok != napi_get_value_bool(env, argv[0], &property_value)) {\
		napi_throw_error(env, NULL, ERROR_NAPI_PARAM_BOOLEAN);\
	}\
	params->property_name = property_value;\
	return argv[0];\
}

// This macro creates getters and setters for an float property
#define PARAMS_FLOAT(property_name) \
static napi_value params_ ## property_name ## _getter(napi_env env, napi_callback_info info) {\
	GETTER_HEADER\
	if (napi_ok != napi_create_double(env, params->property_name, &property_value)) {\
		napi_throw_error(env, NULL, ERROR_NAPI_RETURN_BOOLEAN);\
	}\
	return property_value;\
}\
\
static napi_value params_ ## property_name ## _setter(napi_env env, napi_callback_info info) {\
	SETTER_HEADER\
	double property_value;\
	if (napi_ok != napi_get_value_double(env, argv[0], &property_value)) {\
		napi_throw_error(env, NULL, ERROR_NAPI_PARAM_BOOLEAN);\
	}\
	params->property_name = (float) property_value;\
	return argv[0];\
}

void whisper_full_params_destructor(napi_env env, void* finalize_data, void* finalize_hint) {
	(void) finalize_hint;
	struct whisper_full_params_node_wrapper* params_wrapper = (struct whisper_full_params_node_wrapper*) finalize_data;
	whisper_free_params(params_wrapper->params);
	napi_delete_reference(env, params_wrapper->wrapper_);
	free(params_wrapper);
}

PARAMS_INT(n_threads)
PARAMS_INT(n_max_text_ctx)
PARAMS_INT(offset_ms)
PARAMS_INT(duration_ms)

PARAMS_BOOL(translate)
PARAMS_BOOL(no_context)
PARAMS_BOOL(single_segment)
PARAMS_BOOL(print_special)
PARAMS_BOOL(print_progress)
PARAMS_BOOL(print_realtime)
PARAMS_BOOL(print_timestamps)

// [EXPERIMENTAL] token-level timestamps
PARAMS_BOOL(token_timestamps)
PARAMS_FLOAT(thold_pt)
PARAMS_FLOAT(thold_ptsum)
PARAMS_INT(max_len)
PARAMS_BOOL(split_on_word)
PARAMS_INT(max_tokens)

// [EXPERIMENTAL] speed-up techniques
PARAMS_BOOL(speed_up)
PARAMS_INT(audio_ctx)

// [EXPERIMENTAL] [TDRZ] tinydiarize
PARAMS_BOOL(tdrz_enable)

// TODO initial_prompt
// TODO prompt_tokens
PARAMS_INT(prompt_n_tokens)

PARAMS_BOOL(detect_language)

PARAMS_BOOL(suppress_blank)
PARAMS_BOOL(suppress_non_speech_tokens)

PARAMS_FLOAT(temperature)
PARAMS_FLOAT(max_initial_ts)
PARAMS_FLOAT(length_penalty)

PARAMS_FLOAT(temperature_inc)
PARAMS_FLOAT(entropy_thold)
PARAMS_FLOAT(logprob_thold)
PARAMS_FLOAT(no_speech_thold)

// TODO callbacks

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

static napi_value params_language_getter(napi_env env, napi_callback_info info) {
	size_t argc = 0;
	struct whisper_full_params* params = NULL;

	if (napi_ok != napi_get_cb_info(env, info, &argc, NULL, NULL, (void **) &params) || argc != 0 || params == NULL) {
		napi_throw_error(env, NULL, ERROR_NAPI_PARSE_ARGS);
	}

	napi_value language;
	if (napi_ok != napi_create_string_utf8(env, params->language, NAPI_AUTO_LENGTH, &language)) {
		napi_throw_error(env, NULL, ERROR_NAPI_RETURN_INT);
	}

	return language;
}

static napi_value params_language_setter(napi_env env, napi_callback_info info) {
	size_t argc = 1;
	napi_value argv[1];
	struct whisper_full_params* params = NULL;

	char buf[32]; // should be enough
	size_t len_copied;

	if (napi_ok != napi_get_cb_info(env, info, &argc, argv, NULL, (void **) &params) || argc != 1 || params == NULL) {
		napi_throw_error(env, NULL, ERROR_NAPI_PARSE_ARGS);
	}

	if (napi_ok != napi_get_value_string_utf8(env, argv[0], buf, sizeof(buf), &len_copied)) {
		napi_throw_error(env, NULL, ERROR_NAPI_PARAM_STRING);
	}

	buf[sizeof(buf) - 1] = 0;
	int id = whisper_lang_id(buf);
	if (id < 0)
		id = 0;

	params->language = whisper_lang_str(id);

	return argv[0];
}

static napi_value params_greedy_best_of_getter(napi_env env, napi_callback_info info) {
	GETTER_HEADER
	if (napi_ok != napi_create_int32(env, params->greedy.best_of, &property_value)) {
		napi_throw_error(env, NULL, ERROR_NAPI_RETURN_INT);\
	}
	return property_value;
}

static napi_value params_greedy_best_of_setter(napi_env env, napi_callback_info info) {
	SETTER_HEADER
	int best_of;
	if (napi_ok != napi_get_value_int32(env, argv[0], &best_of)) {
		napi_throw_error(env, NULL, ERROR_NAPI_PARAM_INT);
	}
	params->greedy.best_of = best_of;
	return argv[0];
}

static napi_value params_beam_search_beam_size_getter(napi_env env, napi_callback_info info) {
	GETTER_HEADER
	if (napi_ok != napi_create_int32(env, params->beam_search.beam_size, &property_value)) {
		napi_throw_error(env, NULL, ERROR_NAPI_RETURN_INT);\
	}
	return property_value;
}

static napi_value params_beam_search_beam_size_setter(napi_env env, napi_callback_info info) {
	SETTER_HEADER
	int beam_size;
	if (napi_ok != napi_get_value_int32(env, argv[0], &beam_size)) {
		napi_throw_error(env, NULL, ERROR_NAPI_PARAM_INT);
	}
	params->beam_search.beam_size = beam_size;
	return argv[0];
}

static napi_value params_beam_search_patience_getter(napi_env env, napi_callback_info info) {
	GETTER_HEADER
	if (napi_ok != napi_create_double(env, params->beam_search.patience, &property_value)) {
		napi_throw_error(env, NULL, ERROR_NAPI_RETURN_INT);\
	}
	return property_value;
}

static napi_value params_beam_search_patience_setter(napi_env env, napi_callback_info info) {
	SETTER_HEADER
	double patience;
	if (napi_ok != napi_get_value_double(env, argv[0], &patience)) {
		napi_throw_error(env, NULL, ERROR_NAPI_PARAM_INT);
	}
	params->beam_search.patience = (float) patience;
	return argv[0];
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

	napi_value greedy, beam_search;
	if (napi_ok != napi_create_object(env, &greedy)) {
		napi_throw_error(env, NULL, ERROR_NAPI_RETURN_OBJECT);
	}
	if (napi_ok != napi_create_object(env, &beam_search)) {
		napi_throw_error(env, NULL, ERROR_NAPI_RETURN_OBJECT);
	}

	napi_property_descriptor props_greedy[] = {
		{
			.utf8name   = "best_of",
			.name       = NULL,
			.method     = NULL,
			.getter     = params_greedy_best_of_getter,
			.setter     = params_greedy_best_of_setter,
			.value      = NULL,
			.attributes = napi_default_jsproperty,
			.data       = params_wrapper->params,
		}
	};

	if (napi_ok != napi_define_properties(env, greedy, sizeof(props_greedy) / sizeof(*props_greedy), props_greedy)) {
		napi_throw_error(env, NULL, ERROR_NAPI_DEFINE_PROPERTIES);
	}

	napi_property_descriptor props_beam_search[] = {
		{
			.utf8name   = "beam_size",
			.name       = NULL,
			.method     = NULL,
			.getter     = params_beam_search_beam_size_getter,
			.setter     = params_beam_search_beam_size_setter,
			.value      = NULL,
			.attributes = napi_default_jsproperty,
			.data       = params_wrapper->params,
		},
		{
			.utf8name   = "patience",
			.name       = NULL,
			.method     = NULL,
			.getter     = params_beam_search_patience_getter,
			.setter     = params_beam_search_patience_setter,
			.value      = NULL,
			.attributes = napi_default_jsproperty,
			.data       = params_wrapper->params,
		}
	};

	if (napi_ok != napi_define_properties(env, beam_search, sizeof(props_beam_search) / sizeof(*props_beam_search), props_beam_search)) {
		napi_throw_error(env, NULL, ERROR_NAPI_DEFINE_PROPERTIES);
	}

	napi_property_descriptor props[] = {
		{
			.utf8name   = "strategy",
			.name       = NULL,
			.method     = NULL,
			.getter     = params_strategy_getter,
			.setter     = NULL, // TODO
			.value      = NULL,
			.attributes = napi_enumerable,
			.data       = params_wrapper->params,
		},
		PARAMS_PROPERTY(n_threads),
		PARAMS_PROPERTY(n_max_text_ctx),
		PARAMS_PROPERTY(offset_ms),
		PARAMS_PROPERTY(duration_ms),

		PARAMS_PROPERTY(translate),
		PARAMS_PROPERTY(no_context),
		PARAMS_PROPERTY(single_segment),
		PARAMS_PROPERTY(print_special),
		PARAMS_PROPERTY(print_progress),
		PARAMS_PROPERTY(print_realtime),
		PARAMS_PROPERTY(print_timestamps),

		PARAMS_PROPERTY(token_timestamps),
		PARAMS_PROPERTY(thold_pt),
		PARAMS_PROPERTY(thold_ptsum),
		PARAMS_PROPERTY(max_len),
		PARAMS_PROPERTY(split_on_word),
		PARAMS_PROPERTY(max_tokens),

		PARAMS_PROPERTY(speed_up),
		PARAMS_PROPERTY(audio_ctx),

		PARAMS_PROPERTY(tdrz_enable),

		PARAMS_PROPERTY(prompt_n_tokens),

		PARAMS_PROPERTY(language),
		PARAMS_PROPERTY(detect_language),

		PARAMS_PROPERTY(suppress_blank),
		PARAMS_PROPERTY(suppress_non_speech_tokens),

		PARAMS_PROPERTY(temperature),
		PARAMS_PROPERTY(max_initial_ts),
		PARAMS_PROPERTY(length_penalty),

		PARAMS_PROPERTY(temperature_inc),
		PARAMS_PROPERTY(entropy_thold),
		PARAMS_PROPERTY(logprob_thold),
		PARAMS_PROPERTY(no_speech_thold),

		{
			.utf8name   = "greedy",
			.name       = NULL,
			.method     = NULL,
			.getter     = NULL,
			.setter     = NULL,
			.value      = greedy,
			.attributes = napi_default_jsproperty,
			.data       = NULL,
		},
		{
			.utf8name   = "beam_search",
			.name       = NULL,
			.method     = NULL,
			.getter     = NULL,
			.setter     = NULL,
			.value      = beam_search,
			.attributes = napi_default_jsproperty,
			.data       = NULL,
		},
	};

	if (napi_ok != napi_define_properties(env, obj, sizeof(props) / sizeof(*props), props)) {
		napi_throw_error(env, NULL, ERROR_NAPI_DEFINE_PROPERTIES);
	}

	return obj;
}

