import addon, { WhisperContextWrapper } from "./bindings";
import { is_string } from "./utils";

export function whisper_init_from_file(path_model: string): WhisperContextWrapper | null {
	if (!is_string(path_model))
		return null;

	let ctx = null;
	try {
		ctx = addon.whisper_init_from_file(path_model);
	} catch (e) {
		console.error(e);
	}
	return ctx;
}

export const whisper_full_n_segments = addon.whisper_full_n_segments;

export const whisper_full_get_segment_text = addon.whisper_full_get_segment_text;

