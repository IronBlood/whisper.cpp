export interface Addon {
	whisper_lang_id: (lang: string) => number;
}

const addon: Addon = require("../build/Release/whisper");

export default addon;

