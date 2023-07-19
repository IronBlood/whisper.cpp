import addon from "./bindings";

export const is_string: (x: any) => boolean = x => typeof x === "string" || x instanceof String;

export function whisper_lang_id(lang: string): number {
	if (!is_string(lang)) {
		return -1;
	}
	return addon.whisper_lang_id(lang);
}

export function whisper_lang_str(id: number): string | null {
	if (!Number.isInteger(id)) {
		return null;
	}
	return addon.whisper_lang_str(id);
}

