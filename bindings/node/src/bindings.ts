export interface WhisperContextWrapper {
}

export enum whisper_sampling_strategy {
	WHISPER_SAMPLING_GREEDY,      // similar to OpenAI's GreedyDecoder
	WHISPER_SAMPLING_BEAM_SEARCH, // similar to OpenAI's BeamSearchDecoder
}

export interface WhisperFullParamsWrapper {
	strategy:                   whisper_sampling_strategy;
	n_threads:                  number;
	n_max_text_ctx:             number;
	offset_ms:                  number;
	duration_ms:                number;

	translate:                  boolean;
	no_context:                 boolean;
	single_segment:             boolean;
	print_special:              boolean;
	print_progress:             boolean;
	print_realtime:             boolean;
	print_timestamps:           boolean;

	token_timestamps:           boolean;
	thold_pt:                   number;
	thold_ptsum:                number;
	max_len:                    number;
	split_on_word:              boolean;
	max_tokens:                 number;

	speed_up:                   boolean;
	audio_ctx:                  number;

	tdrz_enable:                boolean;

	prompt_n_tokens:            number;

	language:                   string;
	detect_language:            boolean;

	suppress_blank:             boolean;
	suppress_non_speech_tokens: boolean;

	temperature:                number;
	max_initial_ts:             number;
	length_penalty:             number;

	temperature_inc:            number;
	entropy_thold:              number;
	logprob_thold:              number;
	no_speech_thold:            number;

	greedy: {
		best_of:                number;
	};

	beam_search: {
		beam_size:              number;
		patience:               number;
	};
}

export interface Addon {
	whisper_init_from_file: (path_model: string) => WhisperContextWrapper | null;
	whisper_lang_id: (lang: string) => number;
	whisper_lang_str: (id: number) => string | null;
	whisper_full_default_params: (strategy: whisper_sampling_strategy) => WhisperFullParamsWrapper;
	whisper_full_parallel_i16: (ctx: WhisperContextWrapper, params: WhisperFullParamsWrapper, samples: Int16Array, n_channels: number, n_processors: number) => undefined;
	whisper_full_parallel_f32: (ctx: WhisperContextWrapper, params: WhisperFullParamsWrapper, samples: Float32Array, n_processors: number) => undefined;
	whisper_full_n_segments: (ctx: WhisperContextWrapper) => number;
	whisper_full_get_segment_text: (ctx: WhisperContextWrapper, i: number) => string;
}

const addon: Addon = require("../build/Release/whisper");

export default addon;

