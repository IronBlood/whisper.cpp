export interface WhisperContextWrapper {
}

export enum whisper_sampling_strategy {
	WHISPER_SAMPLING_GREEDY,      // similar to OpenAI's GreedyDecoder
	WHISPER_SAMPLING_BEAM_SEARCH, // similar to OpenAI's BeamSearchDecoder
}

export interface WhisperFullParamsWrapper {
	strategy: whisper_sampling_strategy;
}

export interface Addon {
	whisper_init_from_file: (path_model: string) => WhisperContextWrapper | null;
	whisper_lang_id: (lang: string) => number;
	whisper_lang_str: (id: number) => string | null;
	whisper_full_default_params: (strategy: whisper_sampling_strategy) => WhisperFullParamsWrapper;
	whisper_full_parallel: (ctx: WhisperContextWrapper, params: WhisperFullParamsWrapper, samples: Int16Array, n_channels: number, n_processors: number) => undefined;
	whisper_full_n_segments: (ctx: WhisperContextWrapper) => number;
	whisper_full_get_segment_text: (ctx: WhisperContextWrapper, i: number) => string;
}

const addon: Addon = require("../build/Release/whisper");

export default addon;

