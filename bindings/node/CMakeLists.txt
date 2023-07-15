include(Node)
include_directories("${NODE_HOME}/include/node" ../..)

add_library(whisper-node
	SHARED
	addon/addon.h
	addon/utils.c
	addon/init.c
)

