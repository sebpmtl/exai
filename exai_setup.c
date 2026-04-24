// Forward declarations: telling the compiler these functions exist in other files
void exai_heap_setup(void);
void exai_pipe_setup(void);
#ifdef _WIN32
__declspec(dllexport)
#endif
void exai_setup(void) {
    
    exai_heap_setup();
    exai_pipe_setup();
}
