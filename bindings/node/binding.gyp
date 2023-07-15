{
	"targets": [
		{
			"target_name": "whisper",
			"sources": [
				"addon/init.c",
				"addon/utils.c",
				"addon/main.c"
			],
			"include_dirs": [
				"../..",
			],
			"libraries": [
				"-lwhisper",
			],
			"library_dirs": [
				"../../../build",
			],
		}
	]
}

