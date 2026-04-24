# Add this to ensure the MSW define is passed to the JSON
common.flags = -DMSW

# 1. The name of the final .dll (without the extension)
lib.name = exai

exai.class.sources = exai_setup.c exai_heap.c exai_pipe~.c

# 4. Include the standard Pd Makefile template

PDLIBBUILDER_DIR=../pd-lib-builder/
include $(PDLIBBUILDER_DIR)/Makefile.pdlibbuilder