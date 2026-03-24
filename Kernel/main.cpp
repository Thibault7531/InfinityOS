extern "C" {

    void kernel_main()
    {
        volatile char* video_memory = (volatile char*)0xb8000;

        video_memory[0] = 'I';
        video_memory[1] = 0x07;
        video_memory[2] = 'n';
        video_memory[3] = 0x07;
        video_memory[4] = 'f';
        video_memory[5] = 0x07;
        video_memory[6] = 'i';
        video_memory[7] = 0x07;
        video_memory[8] = 'n';
        video_memory[9] = 0x07;
        video_memory[10] = 'i';
        video_memory[11] = 0x07;
        video_memory[12] = 't';
        video_memory[13] = 0x07;
        video_memory[14] = 'y';
        video_memory[15] = 0x07;

        while(1);
    }

}