include(Node)
include_directories("${NODE_HOME}/include/node" ../..)

add_library(whisper-node
	STATIC
	addon/addon.h
	addon/error.h
	addon/error.c
	addon/utils.c
	addon/init.c
	addon/whisper.c
	addon/whisper_full_params.c
)

