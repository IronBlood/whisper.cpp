const bindings = require("../dist/bindings.js");
const appRoot = require("app-root-path");

const addon = bindings.default;
const { Wav } = require("../dist/dr_wav.js");
const { readFileSync, existsSync } = require("fs");
const { whisper_sampling_strategy } = bindings;

it("test whisper with jfk.wav", () => {
	const wav_file = `${appRoot}/../../samples/jfk.wav`;
	const wav_buffer = readFileSync(wav_file);
	const wav = new Wav(wav_buffer);
	const pcm16 = wav.read_pcm_frames_s16(wav.totalPCMFrameCount * wav.channels);

	const params = addon.whisper_full_default_params(whisper_sampling_strategy.WHISPER_SAMPLING_GREEDY);
	params.print_progress = false;
	const ctx = addon.whisper_init_from_file(`${appRoot}/../../models/ggml-base.en.bin`);

	addon.whisper_full_parallel_i16(ctx, params, pcm16, wav.channels, 1);

	const segments = addon.whisper_full_n_segments(ctx);
	expect(segments).toBe(1);

	const text = addon.whisper_full_get_segment_text(ctx, 0);
	expect(text.trim()).toBe("And so my fellow Americans, ask not what your country can do for you, ask what you can do for your country.");
});

it("test whisper with jfk.pcmf32", () => {
	const wav_file = `${appRoot}/../../samples/jfk.pcmf32`;
	if (!existsSync(wav_file)) {
		fail("Please use the following command to generate the file first\n" + "ffmpeg -i samples/jfk.wav -f f32le -acodec pcm_f32le samples/jfk.pcmf32");
	}

	const wav_buffer = readFileSync(wav_file);
	const pcm = new Float32Array(wav_buffer.buffer);

	const params = addon.whisper_full_default_params(whisper_sampling_strategy.WHISPER_SAMPLING_GREEDY);
	params.print_progress = false;
	const ctx = addon.whisper_init_from_file(`${appRoot}/../../models/ggml-base.en.bin`);

	addon.whisper_full_parallel_f32(ctx, params, pcm, 1);

	const segments = addon.whisper_full_n_segments(ctx);
	expect(segments).toBe(1);

	const text = addon.whisper_full_get_segment_text(ctx, 0);
	expect(text.trim()).toBe("And so my fellow Americans, ask not what your country can do for you, ask what you can do for your country.");
});

