const bindings = require("../dist/bindings.js");

const addon = bindings.default;
const { whisper_sampling_strategy } = bindings;

describe("full params", () => {
	it("params should have 35 properties for now", () => {
		const params = addon.whisper_full_default_params(whisper_sampling_strategy.WHISPER_SAMPLING_BEAM_SEARCH);
		expect(Object.keys(params).length).toBe(35);
	});

	it("check strategy property w/ greedy strategy", () => {
		const params = addon.whisper_full_default_params(whisper_sampling_strategy.WHISPER_SAMPLING_GREEDY);
		expect(params.strategy).toBe(whisper_sampling_strategy.WHISPER_SAMPLING_GREEDY);

		expect(Number.isInteger(params.n_threads)).toBeTruthy();
		expect(params.n_max_text_ctx).toBe(16384);
		expect(params.offset_ms).toBe(0);
		expect(params.duration_ms).toBe(0);

		expect(params.translate).toBeFalsy();
		expect(params.no_context).toBeTruthy();
		expect(params.single_segment).toBeFalsy();
		expect(params.print_special).toBeFalsy();
		expect(params.print_progress).toBeTruthy();
		expect(params.print_realtime).toBeFalsy();
		expect(params.print_timestamps).toBeTruthy();

		expect(params.token_timestamps).toBeFalsy();
		expect(params.thold_pt).toBeCloseTo(0.01);
		expect(params.thold_ptsum).toBeCloseTo(0.01);
		expect(params.max_len).toBe(0);
		expect(params.split_on_word).toBeFalsy();
		expect(params.max_tokens).toBe(0);

		expect(params.speed_up).toBeFalsy();
		expect(params.audio_ctx).toBe(0);

		expect(params.tdrz_enable).toBeFalsy();

		expect(params.prompt_n_tokens).toBe(0);

		expect(params.language).toBe("en");
		expect(params.detect_language).toBeFalsy();

		expect(params.suppress_blank).toBeTruthy();
		expect(params.suppress_non_speech_tokens).toBeFalsy();

		expect(params.temperature).toBeCloseTo(0.0);
		expect(params.max_initial_ts).toBeCloseTo(1.0);
		expect(params.length_penalty).toBeCloseTo(-1.0);

		expect(params.temperature_inc).toBeCloseTo(0.4);
		expect(params.entropy_thold).toBeCloseTo(2.4);
		expect(params.logprob_thold).toBeCloseTo(-1.0);
		expect(params.no_speech_thold).toBeCloseTo(0.6);

		expect(params.greedy.best_of).toBe(2);

		expect(params.beam_search.beam_size).toBe(-1);
		expect(params.beam_search.patience).toBeCloseTo(-1.0);
	});

	it("check strategy property w/ beam search strategy", () => {
		const params = addon.whisper_full_default_params(whisper_sampling_strategy.WHISPER_SAMPLING_BEAM_SEARCH);
		expect(params.strategy).toBe(whisper_sampling_strategy.WHISPER_SAMPLING_BEAM_SEARCH);
		expect(params.greedy.best_of).toBe(-1);
		expect(params.beam_search.beam_size).toBe(2);
		expect(params.beam_search.patience).toBeCloseTo(-1.0);
	});

	it("check strategy property is temporarily readonly", () => {
		const params = addon.whisper_full_default_params(whisper_sampling_strategy.WHISPER_SAMPLING_BEAM_SEARCH);
		expect(params.strategy).toBe(whisper_sampling_strategy.WHISPER_SAMPLING_BEAM_SEARCH);
		params.strategy = whisper_sampling_strategy.WHISPER_SAMPLING_GREEDY;
		expect(params.strategy).toBe(whisper_sampling_strategy.WHISPER_SAMPLING_BEAM_SEARCH);
	});

	it("language get and set", () => {
		const params = addon.whisper_full_default_params(whisper_sampling_strategy.WHISPER_SAMPLING_BEAM_SEARCH);
		expect(params.language).toBe("en");
		params.language = "zh";
		expect(params.language).toBe("zh");
	});

	it("int get set", () => {
		const params = addon.whisper_full_default_params(whisper_sampling_strategy.WHISPER_SAMPLING_BEAM_SEARCH);
		params.n_threads = 100;
		expect(params.n_threads).toBe(100);
	});

	it("bool get set", () => {
		const params = addon.whisper_full_default_params(whisper_sampling_strategy.WHISPER_SAMPLING_BEAM_SEARCH);
		params.translate = false;
		expect(params.translate).toBeFalsy();
		params.translate = true;
		expect(params.translate).toBeTruthy();
	});

	it("float get set", () => {
		const params = addon.whisper_full_default_params(whisper_sampling_strategy.WHISPER_SAMPLING_BEAM_SEARCH);
		params.thold_pt = 4.2;
		expect(params.thold_pt).toBeCloseTo(4.2);
	});
});

