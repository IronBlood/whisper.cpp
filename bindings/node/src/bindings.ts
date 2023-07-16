export interface Addon {
	whisper_lang_id: (lang: string) => number;
	whisper_lang_str: (id: number) => string | null;
}

const addon: Addon = require("../build/Release/whisper");

export default addon;

