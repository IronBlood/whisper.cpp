const {
	whisper_lang_id,
	whisper_lang_str,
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

describe("test_whisper_lang_str", () => {
	it("non integer id should return null", () => {
		expect(whisper_lang_str("")).toBeNull();
		expect(whisper_lang_str(4.2)).toBeNull();
	});

	it("2 -> de", () => {
		expect(whisper_lang_str(2)).toBe("de");
	});

	it("1 -> zh", () => {
		expect(whisper_lang_str(1)).toBe("zh");
	});

	it("9999 -> null", () => {
		expect(whisper_lang_str(9999)).toBeNull();
	});
});

