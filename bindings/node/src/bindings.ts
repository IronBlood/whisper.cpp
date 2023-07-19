export interface WhisperContextWrapper {
}

export interface Addon {
	whisper_init_from_file: (path_model: string) => WhisperContextWrapper | null;
	whisper_lang_id: (lang: string) => number;
	whisper_lang_str: (id: number) => string | null;
	whisper_full_n_segments: (ctx: WhisperContextWrapper) => number;
	whisper_full_get_segment_text: (ctx: WhisperContextWrapper, i: number) => string;
}

const addon: Addon = require("../build/Release/whisper");

export default addon;

