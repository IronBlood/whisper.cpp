const {
	whisper_lang_id,
} = require("..");

describe("test_whisper_lang_id", () => {
	it("non string should return -1", () => {
		expect(whisper_lang_id()).toBe(-1);
	});

	it("de -> 2", () => {
		expect(whisper_lang_id("de")).toBe(2);
	});

	it("german -> 2", () => {
		expect(whisper_lang_id("german")).toBe(2);
	});
});

