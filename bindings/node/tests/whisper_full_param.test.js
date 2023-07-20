const bindings = require("../dist/bindings.js");

const addon = bindings.default;
const { whisper_sampling_strategy } = bindings;

describe("full params", () => {
	it("check strategy property w/ greedy strategy", () => {
		const params = addon.whisper_full_default_params(whisper_sampling_strategy.WHISPER_SAMPLING_GREEDY);
		expect(params.strategy).toBe(whisper_sampling_strategy.WHISPER_SAMPLING_GREEDY);
	});

	it("check strategy property w/ beam search strategy", () => {
		const params = addon.whisper_full_default_params(whisper_sampling_strategy.WHISPER_SAMPLING_BEAM_SEARCH);
		expect(params.strategy).toBe(whisper_sampling_strategy.WHISPER_SAMPLING_BEAM_SEARCH);
	});
});

