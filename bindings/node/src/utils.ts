import addon from "./bindings";

const is_string: (x: any) => boolean = x => typeof x === "string" || x instanceof String;

export function whisper_lang_id(id: string): number {
	if (!is_string(id)) {
		return -1;
	}
	return addon.whisper_lang_id(id);
}

