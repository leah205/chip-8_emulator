#include <stdio.h>
#include <stdlib.h>


short fetchOpcode(unsigned short pc, unsigned char * memory);
int main(){

    //declare variables
    unsigned char memory[4096];
    unsigned char V[16];
    unsigned short I;
    unsigned char delay;
    unsigned char sound;
    unsigned short pc;
    unsigned char sp;
    unsigned int stack[16];
    unsigned char display[32][64];

    //initialise variables
    pc = 0x200;
    sp = 0;

   


    FILE* program = fopen("./test_programs/1-chip8-logo.ch8", "r");

    fseek(program, 0, SEEK_END);
    int size = ftell(program);
    rewind(program);
    size_t elements_read = fread(memory + 0x200, 1, size, program);
   
    //printf("%x\n", memory[pc]);
    //printf("%x\n", memory[pc + 1]);
    short instruction = fetchOpcode(pc, memory);
     printf("%x\n", instruction);
     pc += 2;

     unsigned short nibble1 = instruction & 0xF000;
     unsigned short X = instruction & 0x0F00;
     unsigned short Y = instruction & 0x00F0;
     unsigned short N = instruction & 0x000F;
     unsigned short NN = instruction & 0x00FF;
     unsigned short NNN = instruction & 0x0FFF;


     switch(nibble1){
        case(0x0):
            for(int i = 0; i < 32; i++){
                for(int j = 0; j < 64; j++){
                    display[i][j] = 0;
                }
            }
            break;
        case(0x1):
            pc = NNN;
            break;
        case(0x6):
            V[X] = NN;
            break;
        case(0x7):
            V[X] += NN;
            break;
        case(0xA):
            I = NNN;
            break;
        case(0xD):
            unsigned char x = V[X] & 63;
            unsigned char y = V[Y] & 31;
            V[0xF] = 0;
            for(int i = 0; i < N; i++){
                if(y == 32){
                    break;
                }
                unsigned char sprite = memory[I + N];
                for(int i = 7; i >= 0; i--){
                    if(x == 64){
                        break;
                    }
                    unsigned char mask = 0x1 << i;
                    unsigned char bit = mask & sprite;

                    if(display[y][x] && bit){
                        display[y][x] = 0;
                        V[0xF] = 1;
                    }
                    if(bit && !display[y][x]){
                        display[y][x] = 1;
                    }
                    x += 1;
                }
                y += 1;
                
            }
        
     }


    return 0;
}


short fetchOpcode(unsigned short pc, unsigned char * memory){
    int instruction = (memory[pc] << 8) | (memory[pc + 1]);
    return instruction;
}

