/*
enum drwav_result {
	DRWAV_SUCCESS                       = 0,
	DRWAV_ERROR                         = -1,
	DRWAV_INVALID_ARGS                  = -2,
	DRWAV_INVALID_OPERATION             = -3,
	DRWAV_OUT_OF_MEMORY                 = -4,
	DRWAV_OUT_OF_RANGE                  = -5,
	DRWAV_ACCESS_DENIED                 = -6,
	DRWAV_DOES_NOT_EXIST                = -7,
	DRWAV_ALREADY_EXISTS                = -8,
	DRWAV_TOO_MANY_OPEN_FILES           = -9,
	DRWAV_INVALID_FILE                  = -10,
	DRWAV_TOO_BIG                       = -11,
	DRWAV_PATH_TOO_LONG                 = -12,
	DRWAV_NAME_TOO_LONG                 = -13,
	DRWAV_NOT_DIRECTORY                 = -14,
	DRWAV_IS_DIRECTORY                  = -15,
	DRWAV_DIRECTORY_NOT_EMPTY           = -16,
	DRWAV_END_OF_FILE                   = -17,
	DRWAV_NO_SPACE                      = -18,
	DRWAV_BUSY                          = -19,
	DRWAV_IO_ERROR                      = -20,
	DRWAV_INTERRUPT                     = -21,
	DRWAV_UNAVAILABLE                   = -22,
	DRWAV_ALREADY_IN_USE                = -23,
	DRWAV_BAD_ADDRESS                   = -24,
	DRWAV_BAD_SEEK                      = -25,
	DRWAV_BAD_PIPE                      = -26,
	DRWAV_DEADLOCK                      = -27,
	DRWAV_TOO_MANY_LINKS                = -28,
	DRWAV_NOT_IMPLEMENTED               = -29,
	DRWAV_NO_MESSAGE                    = -30,
	DRWAV_BAD_MESSAGE                   = -31,
	DRWAV_NO_DATA_AVAILABLE             = -32,
	DRWAV_INVALID_DATA                  = -33,
	DRWAV_TIMEOUT                       = -34,
	DRWAV_NO_NETWORK                    = -35,
	DRWAV_NOT_UNIQUE                    = -36,
	DRWAV_NOT_SOCKET                    = -37,
	DRWAV_NO_ADDRESS                    = -38,
	DRWAV_BAD_PROTOCOL                  = -39,
	DRWAV_PROTOCOL_UNAVAILABLE          = -40,
	DRWAV_PROTOCOL_NOT_SUPPORTED        = -41,
	DRWAV_PROTOCOL_FAMILY_NOT_SUPPORTED = -42,
	DRWAV_ADDRESS_FAMILY_NOT_SUPPORTED  = -43,
	DRWAV_SOCKET_NOT_SUPPORTED          = -44,
	DRWAV_CONNECTION_RESET              = -45,
	DRWAV_ALREADY_CONNECTED             = -46,
	DRWAV_NOT_CONNECTED                 = -47,
	DRWAV_CONNECTION_REFUSED            = -48,
	DRWAV_NO_HOST                       = -49,
	DRWAV_IN_PROGRESS                   = -50,
	DRWAV_CANCELLED                     = -51,
	DRWAV_MEMORY_ALREADY_MAPPED         = -52,
	DRWAV_AT_END                        = -53,
};
*/

enum drwav_seek_origin {
	START,
	CURRENT,
};

const ERRORS = {
	INVALID_FORMAT: new Error("Invalid format"),
	INVALID_LENGTH: new Error("Invalid length"),
	NOT_IMPLEMENTED: new Error("Not Implemented"),
};

enum DR_WAV_FORMAT {
	PCM        = 0x1,
	ADPCM      = 0x2,
	IEEE_FLOAT = 0x3,
	ALAW       = 0x6,
	MULAW      = 0x7,
	DVI_ADPCM  = 0x11,
	EXTENSIBLE = 0xFFFE,
};

const DRWAV_SEQUENTIAL    = 0x01;
//const DRWAV_WITH_METADATA = 0x02;

enum drwav_container {
	riff,
	rifx,
	w64,
	rf64,
	aiff,
};

const DRWAV_MAX_SAMPLE_RATE     = 384000;
const DRWAV_MAX_CHANNELS        = 256;
const DRWAV_MAX_BITS_PER_SAMPLE = 64;

/** 66666972-912E-11CF-A5D6-28DB04C10000 */
const drwavGUID_W64_RIFF = new Uint8Array([ 0x72,0x69,0x66,0x66, 0x2E,0x91, 0xCF,0x11, 0xA5,0xD6, 0x28,0xDB,0x04,0xC1,0x00,0x00 ]);
/** 65766177-ACF3-11D3-8CD1-00C04F8EDB8A */
const drwavGUID_W64_WAVE = new Uint8Array([ 0x77,0x61,0x76,0x65, 0xF3,0xAC, 0xD3,0x11, 0x8C,0xD1, 0x00,0xC0,0x4F,0x8E,0xDB,0x8A ]);
/** 20746D66-ACF3-11D3-8CD1-00C04F8EDB8A */
const drwavGUID_W64_FMT  = new Uint8Array([ 0x66,0x6D,0x74,0x20, 0xF3,0xAC, 0xD3,0x11, 0x8C,0xD1, 0x00,0xC0,0x4F,0x8E,0xDB,0x8A ]);
/** 74636166-ACF3-11D3-8CD1-00C04F8EDB8A */
const drwavGUID_W64_FACT = new Uint8Array([ 0x66,0x61,0x63,0x74, 0xF3,0xAC, 0xD3,0x11, 0x8C,0xD1, 0x00,0xC0,0x4F,0x8E,0xDB,0x8A ]);
/** 61746164-ACF3-11D3-8CD1-00C04F8EDB8A */
const drwavGUID_W64_DATA = new Uint8Array([ 0x64,0x61,0x74,0x61, 0xF3,0xAC, 0xD3,0x11, 0x8C,0xD1, 0x00,0xC0,0x4F,0x8E,0xDB,0x8A ]);
/** 6C706D73-ACF3-11D3-8CD1-00C04F8EDB8A */
//const drwavGUID_W64_SMPL = new Uint8Array([ 0x73,0x6D,0x70,0x6C, 0xF3,0xAC, 0xD3,0x11, 0x8C,0xD1, 0x00,0xC0,0x4F,0x8E,0xDB,0x8A ]);

interface drwav_chunk_header {
	id: {
		fourcc?: string,
		guid?:   Uint8Array;
	};
	sizeInBytes: number;
	/**
	* RIFF = 2 byte alignment.
	* W64  = 8 byte alignment.
	*/
	paddingSize: number;
}

interface drwav_fmt {
	/** uint16 */
	formatTag:          number;
	/** uint16 1 for mono, 2 for stereo */
	channels:           number;
	/** uint32 Usually something like 44100 */
	sampleRate:         number;
	/** uint32 Average bytes per second */
	avgBytesPerSec:     number;
	/** uint16 Block align, this is equal to number of channels * bytes per sample*/
	blockAlign:         number;
	/** uint16 */
	bitsPerSample:      number;
	/** uint16 */
	extendedSize:       number;
	/** uint16 */
	validBitsPerSample: number;
	/** uint32 */
	channelMask:        number;
	subFormat:          Uint8Array;
}

// struct drwav__memory_stream
class MemoryStream {
	private data:           Uint8Array;
	private view:           DataView;
	private dataSize:       number;
	private currentReadPos: number;

	constructor(data: Uint8Array) {
		this.data = data;
		this.view = new DataView(data.buffer);
		this.dataSize = data.length;
		this.currentReadPos = 0;
	}

	size() {
		return this.dataSize;
	}

	cursor() {
		return this.currentReadPos;
	}

	seek(offset: number, mode: drwav_seek_origin = drwav_seek_origin.CURRENT) {
		if (mode == drwav_seek_origin.CURRENT) {
			if (offset > 0) {
				if (this.currentReadPos + offset > this.dataSize) {
					offset = this.dataSize - this.currentReadPos;
				}
			} else {
				if (this.currentReadPos < -offset) {
					offset = -this.currentReadPos;
				}
			}
			this.currentReadPos += offset;
		} else {
			this.currentReadPos = (offset < 0)
				? 0
				: (offset <= this.dataSize)
				? offset
				: this.dataSize;
		}
	}

	parse_array(length: number) {
		if (this.currentReadPos + length >= this.dataSize) {
			throw ERRORS.INVALID_LENGTH;
		}

		const arr = this.data.subarray(this.currentReadPos, this.currentReadPos + length);
		this.currentReadPos += length;
		return arr;
	}

	parse_string(length: number) {
		return new TextDecoder().decode(this.parse_array(length));
	}

	read_int16(is_little_endian: boolean) {
		const n = this.view.getInt16(this.currentReadPos, is_little_endian);
		this.currentReadPos += 2;
		return n;
	}

	read_uint16(is_little_endian: boolean) {
		const n = this.view.getUint16(this.currentReadPos, is_little_endian);
		this.currentReadPos += 2;
		return n;
	}

	read_uint32(is_little_endian: boolean) {
		const n = this.view.getUint32(this.currentReadPos, is_little_endian);
		this.currentReadPos += 4;
		return n;
	}

	read_uint64() {
		let n = 0;
		for (let i = 0; i < 8; i++) {
			n |= this.data[this.currentReadPos + i] * Math.pow(2, i * 8);
		}
		this.currentReadPos += 8;
		return n;
	}

	// checked
	read_chunk_header(container: drwav_container): drwav_chunk_header {
		if (container == drwav_container.riff || container == drwav_container.rifx || container == drwav_container.rf64 || container == drwav_container.aiff) {
			const fourcc = this.parse_string(4);
			const sizeInBytes = this.read_uint32(!drwav_is_container_be(container));
			const paddingSize = drwav__chunk_padding_size_riff(sizeInBytes);

			return {
				id: {
					fourcc,
				},
				sizeInBytes,
				paddingSize,
			};
		} else if (container == drwav_container.w64) {
			const guid = this.parse_array(16);
			const sizeInBytes = this.read_uint64() - 24;
			const paddingSize = drwav__chunk_padding_size_w64(sizeInBytes);

			return {
				id: {
					guid,
				},
				sizeInBytes,
				paddingSize,
			};
		} else {
			throw ERRORS.INVALID_FORMAT;
		}
	}

	read_aiff_extented_to_s64() {
		let exponent = this.data[this.currentReadPos + 0] << 8 | this.data[this.currentReadPos + 1];
		this.currentReadPos += 2;

		let significand = 0n;
		for (let i = 0; i < 8; i++) {
			significand = significand * 256n /* 2 ^ 8 */ + BigInt(this.data[this.currentReadPos]);
			this.currentReadPos++;
		}

		let sign = exponent >> 15;

		exponent &= 0x7FFF;

		if (exponent == 0 && significand == 0n) {
			return 0n;
		} else if (exponent == 0x7fff) {
			return sign ? -0x8000_0000_0000_0000n : 0x7fff_ffff_ffff_ffffn;
		}

		exponent -= 16383;

		if (exponent > 63) {
			return sign ? -0x8000_0000_0000_0000n : 0x7fff_ffff_ffff_ffffn;
		} else if (exponent < 1) {
			return 0n;
		}

		return sign ? -significand : significand;
	}
}

export class Wav {
	container:           drwav_container;
	fmt:                 drwav_fmt;
	sampleRate:          number;
	channels:            number;
	bitsPerSample:       number;
	translatedFormatTag: number;
	dataChunkDataSize:   number;
	totalPCMFrameCount:  number;
	dataChunkDataPos:    number;
	metadataCount:       number;
	bytesRemaining:      number;
	aiff: {
		isLE:       boolean;
		isUnsigned: boolean;
	};
	private memoryStream: MemoryStream;

	constructor(buffer: Uint8Array, flags: number = 0) {
		this.memoryStream = new MemoryStream(buffer);
		this.metadataCount = 0;

		const sequential = (flags & DRWAV_SEQUENTIAL) != 0;
		let foundChunk_fmt  = false;
		let foundChunk_data = false;
		let fmt: drwav_fmt;
		let dataChunkSize = 0;
		let sampleCountFromFactChunk = 0;
		let translatedFormatTag: number;
		let isAIFCFormType: boolean;
		let chunkSize: number;
		let aiffFrameCount: number = 0;
		//let metadataStartPos: number;

		// checked block 1 start
		let riff = this.memoryStream.parse_string(4);
		if (riff === "RIFF") {
			this.container = drwav_container.riff;
		} else if (riff === "RIFX") {
			this.container = drwav_container.rifx;
		} else if (riff === "riff") {
			this.container = drwav_container.w64;
			const riff2 = this.memoryStream.parse_array(12);

			for (let i = 0; i < 12; i++) {
				if (riff2[i] != drwavGUID_W64_RIFF[i+4])
					throw ERRORS.INVALID_FORMAT;
			}
		} else if (riff === "RF64") {
			this.container = drwav_container.rf64;
		} else if (riff === "FORM") {
			this.container = drwav_container.aiff;
		} else {
			throw ERRORS.INVALID_FORMAT;
		}
		// checked block 1 end

		// checked block 2 start
		if (this.container == drwav_container.riff
			|| this.container == drwav_container.rifx
			|| this.container == drwav_container.rf64) {
			if (this.container == drwav_container.riff || this.container == drwav_container.rifx) {
				chunkSize = this.memoryStream.read_uint32(!drwav_is_container_be(this.container));
				if (chunkSize < 36) {
					throw ERRORS.INVALID_FORMAT;
				}
			} else {
				chunkSize = this.memoryStream.read_uint32(true);
				if (chunkSize != 0xFFFFFFFF) {
					throw ERRORS.INVALID_FORMAT;
				}
			}

			let wave = this.memoryStream.parse_string(4);
			if (wave !== "WAVE") {
				throw ERRORS.INVALID_FORMAT;
			}
		} else if (this.container == drwav_container.w64) {
			chunkSize = this.memoryStream.read_uint64();
			if (chunkSize < 80) {
				throw ERRORS.INVALID_FORMAT;
			}

			const wave = this.memoryStream.parse_array(16);
			if (!drwav_guid_equal(wave, drwavGUID_W64_WAVE)) {
				throw ERRORS.INVALID_FORMAT;
			}
		} else if (this.container == drwav_container.aiff) {
			chunkSize = this.memoryStream.read_uint32(false);
			if (chunkSize < 18) {
				throw ERRORS.INVALID_FORMAT;
			}

			const aiff = this.memoryStream.parse_string(4);
			if (aiff == "AIFF") {
				isAIFCFormType = false;
			} else if (aiff == "AIFC") {
				isAIFCFormType = true;
			} else {
				throw ERRORS.INVALID_FORMAT;
			}
		} else {
			throw ERRORS.INVALID_FORMAT;
		}
		// checked block 2 end

		// checked block 3 start
		// ds64 chunk comes next for RF64, before "fmt "
		if (this.container == drwav_container.rf64) {
			let header = this.memoryStream.read_chunk_header(this.container);
			if (header.id.fourcc != "ds64") {
				throw ERRORS.INVALID_FORMAT;
			}

			let bytesRemainingInChunk = header.sizeInBytes + header.paddingSize;

			// skip size of the RIFF chunk
			this.memoryStream.seek(8);
			bytesRemainingInChunk -= 8;

			// next 8 bytes is the size of the "data" chunk
			dataChunkSize = this.memoryStream.read_uint64();
			bytesRemainingInChunk -= 8;

			// next 8 bytes usually derived from the FACT chunk
			sampleCountFromFactChunk = this.memoryStream.read_uint64();
			bytesRemainingInChunk -= 8;

			// skip everything else
			this.memoryStream.seek(bytesRemainingInChunk);
		}
		// checked block 3 end

		//metadataStartPos = this.memoryStream.cursor();

		// skip isProcessingMetadata and metadataParser

		// checked block 4 start
		// from here on out, chunks might be in any order
		// in sequential mode we need to get out oof the loop
		// as soon as we find the data chunk because we won't be able to seek back
		for (;;) {
			let header = this.memoryStream.read_chunk_header(this.container);
			let chunkSize = header.sizeInBytes;

			// "fmt "
			if (drwav__check_chunk_type(this.container, header, "fmt ")) {
				foundChunk_fmt = true;
				const formatTag      = this.memoryStream.read_uint16(!drwav_is_container_be(this.container));
				const channels       = this.memoryStream.read_uint16(!drwav_is_container_be(this.container));
				const sampleRate     = this.memoryStream.read_uint32(!drwav_is_container_be(this.container));
				const avgBytesPerSec = this.memoryStream.read_uint32(!drwav_is_container_be(this.container));
				const blockAlign     = this.memoryStream.read_uint16(!drwav_is_container_be(this.container));
				const bitsPerSample  = this.memoryStream.read_uint16(!drwav_is_container_be(this.container));
				fmt = {
					formatTag,
					channels,
					sampleRate,
					avgBytesPerSec,
					blockAlign,
					bitsPerSample,
					extendedSize: 0,
					validBitsPerSample: 0,
					channelMask: 0,
					subFormat: null,
				};

				let bytesReadedSoFar = 16;
				if (header.sizeInBytes > 16) {
					fmt.extendedSize = this.memoryStream.read_uint16(!drwav_is_container_be(this.container));
					bytesReadedSoFar += 2;
					if (fmt.extendedSize > 0) {
						if (fmt.formatTag == DR_WAV_FORMAT.EXTENSIBLE && fmt.extendedSize != 22) {
							throw ERRORS.INVALID_FORMAT;
						}
						if (fmt.formatTag == DR_WAV_FORMAT.EXTENSIBLE) {
							fmt.validBitsPerSample = this.memoryStream.read_uint16(!drwav_is_container_be(this.container));
							fmt.channelMask        = this.memoryStream.read_uint32(!drwav_is_container_be(this.container));
							fmt.subFormat          = this.memoryStream.parse_array(16);
						} else {
							this.memoryStream.seek(fmt.extendedSize);
						}
						bytesReadedSoFar += fmt.extendedSize;
					}
					this.memoryStream.seek(header.sizeInBytes - bytesReadedSoFar);
				}

				if (header.paddingSize > 0) {
					this.memoryStream.seek(header.paddingSize);
				}

				continue;
			}

			// "data"
			if (drwav__check_chunk_type(this.container, header, "data")) {
				foundChunk_data = true;
				this.dataChunkDataPos = this.memoryStream.cursor();
				if (this.container != drwav_container.rf64) { // rf64 always 0xFFFFFFFF here
					dataChunkSize = chunkSize;
				}

				break; // no need to keep reading beyond the data chunk
			}

			// "fact"
			if (drwav__check_chunk_type(this.container, header, "fact")) {
				if (this.container == drwav_container.riff || this.container == drwav_container.rifx) {
					if (this.translatedFormatTag == DR_WAV_FORMAT.ADPCM) {
						sampleCountFromFactChunk = this.memoryStream.read_uint32(!drwav_is_container_be(this.container))
					} else {
						sampleCountFromFactChunk = 0;
						this.memoryStream.seek(4);
					}
					chunkSize -= 4;
				} else if (this.container == drwav_container.w64) {
					sampleCountFromFactChunk = this.memoryStream.read_uint64();
					chunkSize -= 8;
				} else if (this.container == drwav_container.rf64) {
					// retrieved from the ds64 chunk earlier
				}

				chunkSize += header.paddingSize;
				this.memoryStream.seek(chunkSize);
				continue;
			}

			// "COMM", AIFF/AIFC only
			if (this.container == drwav_container.aiff && header.id.fourcc == "COMM") {
				foundChunk_fmt = true;

				let commDataBytesToRead: number;

				if (isAIFCFormType) {
					commDataBytesToRead = 24;
					if (header.sizeInBytes < commDataBytesToRead) {
						throw ERRORS.INVALID_FORMAT;
					}
				} else {
					commDataBytesToRead = 18;
					if (header.sizeInBytes != commDataBytesToRead) {
						throw ERRORS.INVALID_FORMAT;
					}
				}

				let channels         = this.memoryStream.read_uint16(!drwav_is_container_be(this.container));
				let frameCount       = this.memoryStream.read_uint32(!drwav_is_container_be(this.container));
				let sampleSizeInBits = this.memoryStream.read_uint16(!drwav_is_container_be(this.container));
				let sampleRate       = this.memoryStream.read_aiff_extented_to_s64();

				if (sampleRate < 0 || sampleRate > 0xFFFFFFFF) {
					throw ERRORS.INVALID_FORMAT;
				}

				let compressionFormat: number;
				if (isAIFCFormType) {
					const type = this.memoryStream.parse_string(4);

					if (type == "NONE") {
						compressionFormat = DR_WAV_FORMAT.PCM;
					} else if (type == "raw ") {
						compressionFormat = DR_WAV_FORMAT.PCM;
						if (sampleSizeInBits == 8) {
							this.aiff.isUnsigned = true;
						}
					} else if (type == "sowt") {
						compressionFormat = DR_WAV_FORMAT.PCM;
						this.aiff.isLE = true;
					} else if (type == "fl32" || type == "FL32"
						|| type == "fl64" || type == "FL64"
					) {
						compressionFormat = DR_WAV_FORMAT.IEEE_FLOAT;
					} else if (type == "alaw" || type == "ALAW") {
						compressionFormat = DR_WAV_FORMAT.ALAW;
					} else if (type == "ulaw" || type == "ULAW") {
						compressionFormat = DR_WAV_FORMAT.MULAW;
					} else if (type == "ima4") {
						compressionFormat = DR_WAV_FORMAT.DVI_ADPCM;
						sampleSizeInBits = 4;
						throw ERRORS.INVALID_FORMAT;
					} else {
						throw ERRORS.INVALID_FORMAT;
					}
				} else {
					compressionFormat = DR_WAV_FORMAT.PCM;
				}

				aiffFrameCount = frameCount;

				fmt = {
					formatTag: compressionFormat,
					channels: channels,
					sampleRate: Number(sampleRate),
					bitsPerSample: sampleSizeInBits,
					blockAlign: channels * sampleSizeInBits / 8,
					avgBytesPerSec: channels * sampleSizeInBits * Number(sampleRate) / 8,
					extendedSize: 0,
					validBitsPerSample: 0,
					channelMask: 0,
					subFormat: null,
				}

				if (fmt.blockAlign == 0 && compressionFormat == DR_WAV_FORMAT.DVI_ADPCM) {
					fmt.blockAlign = 34 * fmt.channels;
				}

				if (compressionFormat == DR_WAV_FORMAT.ALAW || compressionFormat == DR_WAV_FORMAT.MULAW) {
					if (fmt.bitsPerSample > 8) {
						fmt.bitsPerSample = 8;
						fmt.blockAlign = fmt.channels;
					}
				}

				fmt.bitsPerSample += (fmt.bitsPerSample & 7);

				if (isAIFCFormType) {
					this.memoryStream.seek(chunkSize - commDataBytesToRead);
				}

				continue;
			}

			// "SSND", AIFF/AIFC only
			if (this.container == drwav_container.aiff && header.id.fourcc == "SSND") {
				foundChunk_data = true;
				let offset = this.memoryStream.read_uint32(!drwav_is_container_be(this.container));
				this.memoryStream.seek(4 + offset);
				this.dataChunkDataPos = this.memoryStream.cursor();
				dataChunkSize = chunkSize;
				break;
			}

			this.memoryStream.seek(chunkSize + header.paddingSize);
		}
		// checked block 4 end

		if (!foundChunk_fmt || !foundChunk_data) {
			throw ERRORS.INVALID_FORMAT;
		}

		if (
			(fmt.sampleRate    == 0 || fmt.sampleRate    > DRWAV_MAX_SAMPLE_RATE    ) ||
			(fmt.channels      == 0 || fmt.channels      > DRWAV_MAX_CHANNELS       ) ||
			(fmt.bitsPerSample == 0 || fmt.bitsPerSample > DRWAV_MAX_BITS_PER_SAMPLE) ||
			fmt.blockAlign     == 0) {
			throw ERRORS.INVALID_FORMAT;
		}

		translatedFormatTag = fmt.formatTag;
		if (translatedFormatTag == DR_WAV_FORMAT.EXTENSIBLE) {
			const view = new DataView(fmt.subFormat.buffer);
			translatedFormatTag = view.getUint16(0, !drwav_is_container_be(this.container));
		}

		if (!sequential) {
			this.memoryStream.seek(this.dataChunkDataPos, drwav_seek_origin.START);
		}

		// assume the rest of the file is audio data, fix
		if (dataChunkSize == 0xFFFFFFFF && (this.container == drwav_container.riff || this.container == drwav_container.rifx)) {
			dataChunkSize = this.memoryStream.size() - this.memoryStream.cursor() + 1;
		}

		this.memoryStream.seek(this.dataChunkDataPos, drwav_seek_origin.START);

		this.fmt                 = fmt;
		this.sampleRate          = fmt.sampleRate;
		this.channels            = fmt.channels;
		this.bitsPerSample       = fmt.bitsPerSample;
		this.bytesRemaining      = dataChunkSize;
		this.translatedFormatTag = translatedFormatTag;
		this.dataChunkDataSize   = dataChunkSize;

		if (sampleCountFromFactChunk != 0) {
			this.totalPCMFrameCount = sampleCountFromFactChunk;
		} else if (aiffFrameCount != 0) {
			this.totalPCMFrameCount = aiffFrameCount;
		} else {
			let bytesPerFrame = this.get_bytes_per_pcm_frame();
			if (bytesPerFrame == 0) {
				throw ERRORS.INVALID_FORMAT;
			}

			this.totalPCMFrameCount = dataChunkSize / bytesPerFrame;

			if (this.translatedFormatTag == DR_WAV_FORMAT.ADPCM) {
				let blockCount = dataChunkSize / fmt.blockAlign;
				if ((blockCount * fmt.blockAlign) < dataChunkSize) {
					blockCount += 1;
				}
				let totalBlockHeaderSizeInBytes = blockCount * (6 * fmt.channels);
				this.totalPCMFrameCount = (dataChunkSize - totalBlockHeaderSizeInBytes) * 2 / fmt.channels;
			}

			if (this.translatedFormatTag == DR_WAV_FORMAT.DVI_ADPCM) {
				let blockCount = dataChunkSize / fmt.blockAlign;
				if ((blockCount * fmt.blockAlign) < dataChunkSize) {
					blockCount += 1;
				}
				let totalBlockHeaderSizeInBytes = blockCount * (4 * fmt.channels);
				this.totalPCMFrameCount = (dataChunkSize - totalBlockHeaderSizeInBytes) * 2 / fmt.channels;
				this.totalPCMFrameCount += blockCount;
			}
		}

		// some formats only support a certain number of channels
		if (this.translatedFormatTag == DR_WAV_FORMAT.ADPCM || this.translatedFormatTag == DR_WAV_FORMAT.DVI_ADPCM) {
			if (this.channels > 2) {
				throw ERRORS.INVALID_FORMAT;
			}
		}

		if (this.get_bytes_per_pcm_frame() == 0) {
			throw ERRORS.INVALID_FORMAT;
		}
	}

	read_pcm_frames_s16(framesToRead: number): Int16Array | null {
		if (framesToRead == 0)
			return null;

		const pcm16 = new Int16Array(this.totalPCMFrameCount * this.channels);

		const DRWAV_SIZE_MAX = 18446744073709551615n

		if (framesToRead * this.channels * 2 > DRWAV_SIZE_MAX) {
			framesToRead = Number(DRWAV_SIZE_MAX / 2n / BigInt(this.channels));
		}

		if (this.translatedFormatTag == DR_WAV_FORMAT.PCM) {
			this.read_pcm_frames_s16__pcm(framesToRead, pcm16);
		}

		if (this.translatedFormatTag == DR_WAV_FORMAT.IEEE_FLOAT) {
			//this.read_pcm_frames_s16__ieee(framesToRead, pcm16);
			throw ERRORS.NOT_IMPLEMENTED;
		}

		if (this.translatedFormatTag == DR_WAV_FORMAT.ALAW) {
			//this.read_pcm_frames_s16__alaw(framesToRead, pcm16);
			throw ERRORS.NOT_IMPLEMENTED;
		}

		if (this.translatedFormatTag == DR_WAV_FORMAT.MULAW) {
			//this.read_pcm_frames_s16__mulaw(framesToRead, pcm16);
			throw ERRORS.NOT_IMPLEMENTED;
		}

		if (this.translatedFormatTag == DR_WAV_FORMAT.ADPCM) {
			//this.read_pcm_frames_s16__msadpcm(framesToRead, pcm16);
			throw ERRORS.NOT_IMPLEMENTED;
		}

		if (this.translatedFormatTag == DR_WAV_FORMAT.DVI_ADPCM) {
			//this.read_pcm_frames_s16__ima(framesToRead, pcm16);
			throw ERRORS.NOT_IMPLEMENTED;
		}

		return pcm16;
	}

	private get_bytes_per_pcm_frame() {
		const bytesPerFrame = (this.bitsPerSample & 0x7) == 0
			? (this.bitsPerSample * this.channels) >> 3
			: this.fmt.blockAlign;

		if (this.translatedFormatTag == DR_WAV_FORMAT.ALAW || this.translatedFormatTag == DR_WAV_FORMAT.MULAW) {
			if (bytesPerFrame != this.channels)
				return 0;
		}

		return bytesPerFrame;
	}

	private read_pcm_frames_s16__pcm(framesToRead: number, bufferOut: Int16Array) {
		if (this.translatedFormatTag == DR_WAV_FORMAT.PCM && this.bitsPerSample == 16) {
			return this.read_pcm_frames(framesToRead, bufferOut);
		}

		throw ERRORS.NOT_IMPLEMENTED;
	}

	private read_pcm_frames(framesToRead: number, bufferOut: Int16Array) {
		let i = 0;
		const is_little_endian = !drwav_is_container_be(this.container);
		while (i < framesToRead) {
			bufferOut[i] = this.memoryStream.read_int16(is_little_endian);
			i++;
		}

		// check signed / unsigned for AIFF
		if (this.container == drwav_container.aiff && this.bitsPerSample == 8 && this.aiff.isUnsigned == false) {
			const bufferOut_u8 = new Uint8Array(bufferOut.buffer);
			for (let iSample = 0; iSample < i * this.channels; iSample++) {
				bufferOut_u8[iSample] += 128;
			}
		}
		return i;
	}
}

const drwav_is_container_be = (container: drwav_container) => container == drwav_container.rifx || container == drwav_container.aiff;

const drwav_guid_equal = (a: Uint8Array, b: Uint8Array) => {
	if (a == null || b == null || a.length != 16 || b.length != 16)
		return false;

	for (let i = 0; i < 16; i++) {
		if (a[i] != b[i])
			return false;
	}

	return true;
}

const drwav__chunk_padding_size_riff = (chunkSize: number) => chunkSize % 2;
const drwav__chunk_padding_size_w64  = (chunkSize: number) => chunkSize % 8;

const drwav__check_chunk_type = (container: drwav_container, header: drwav_chunk_header, type: string) => {
	if (container == drwav_container.riff
		|| container == drwav_container.rifx
		|| container == drwav_container.rf64) {
		return header.id.fourcc == type;
	} else if (container == drwav_container.w64) {
		let guid: Uint8Array | null;
		switch (type) {
			case "fmt ": guid = drwavGUID_W64_FMT ; break;
			case "data": guid = drwavGUID_W64_DATA; break;
			case "fact": guid = drwavGUID_W64_FACT; break;
			default: guid = null;
		}
		return drwav_guid_equal(header.id.guid, guid);
	} else {
		return false;
	}
}

