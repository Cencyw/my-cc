#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <memory.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
const int MAX_LEN = 65536;
char *src_buf = NULL;
long *pc, *sp, *bp;
long ax;
long *text, //for code
    *data, //only for string  
    *stack;

int token;
enum {
    //32
    IMM,
    LDC,
    LDI,
    SI,
    SC,
    PUSH,
    JUMP,
    JZ,
    JNZ,
    CALL,
    RET,
    ENT,
    ADJ,
    LEV,
    LEA,
    //operators op1(stack top), op2(ax), result in ax
    OR,
    AND,
    EQ,
    NE,
    LT,
    GT,
    LE,
    GE,
    SHL,
    SHR,
    ADD,
    SUB,
    MUL,
    DIV,
    MOD,
    EXIT,
    OPEN,
    CLOS,
    READ,
    PRTF,
    MALC,
    MSET,
    MCMP,
    //...
};
void init_vm(){
    pc = bp = sp =0;
    ax = 0;
    
    text = (long *)malloc(MAX_LEN);
    data = (long *)malloc(MAX_LEN);
    stack = (long *)malloc(MAX_LEN);
    memset(text, 0, MAX_LEN);
    memset(data, 0, MAX_LEN);
    memset(stack, 0, MAX_LEN);
    sp = (long *)(stack + MAX_LEN);
}

void vm_run(){
    pc = text;
    while(1){
        long op = *pc++;
        if(op==IMM) {ax = *pc++;}
        else if(op==LDC) {ax = *(char * )ax;}
        else if(op==LDI) {ax = *(long *)ax;}
        else if(op==SI) {*(long *)sp++ = ax;}
        else if(op==SC) {*(char *)sp++ = ax;}
        else if(op==PUSH) {*--sp = ax;}
        else if(op==JUMP) {pc = (long *)ax;}
        else if(op==JZ) {pc = ax ? pc + 1 : (long *)*pc++;}
        else if(op==JNZ){pc = ax ? (long *)*pc++ : pc + 1;}
        else if(op==CALL){*--sp = (long)(pc + 1); pc = (long *)ax;}
        else if(op==RET){pc = (long *)*sp++;}
        else if(op==ENT){*--sp = (long)bp; bp = sp; sp = sp - *pc++;}
        else if(op==ADJ){sp = sp + *pc++;}
        else if(op==LEV){sp = bp; bp = (long *)*sp++; pc = (long *)*sp++;}
        else if(op==LEA){ax = (long)(bp + *pc++);}
        else if(op==OR) {ax = ax | *sp++;}
        else if(op==AND) {ax = ax & *sp++;}
        else if(op==EQ) {ax = ax == *sp++;}
        else if(op==NE) {ax = ax != *sp++;}
        else if(op==LT) {ax = ax < *sp++;}
        else if(op==GT) {ax = ax > *sp++;}
        else if(op==LE) {ax = ax <= *sp++;}
        else if(op==GE) {ax = ax >= *sp++;}
        else if(op==SHL){ax = *sp++ << ax;}
        else if(op==SHR){ax = *sp++ >> ax;}
        else if(op==ADD){ax = *sp++ + ax;}
        else if(op==SUB){ax = *sp++ - ax;}
        else if(op==MUL){ax = *sp++ * ax;}
        else if(op==DIV){ax = *sp++ / ax;}
        else if(op==MOD){ax = *sp++ % ax;}
        //special op
        else if(op==EXIT){printf("exit(%ld)\n",*sp); return;}
        else if(op==OPEN){ax = (long)open((char *)sp[1], sp[0]);}
        else if(op==CLOS){ax = (long)close(sp[0]);}
        else if(op==READ){ax = (long)read(sp[2], (char *)sp[1], sp[0]);}
        else if(op==PRTF){ax = (long)printf((char *)sp[0], ax, sp[1], sp[2], sp[3], sp[4], sp[5]);}
        else if(op==MALC){ax = (long)malloc(sp[0]);}
        else if(op==MSET){ax = (long)memset((char *)sp[0], sp[1], sp[2]);}
        else if(op==MCMP){ax = (long)memcmp((char *)sp[0], (char *)sp[1], sp[2]);}
        else {
            printf("Unknown instruction:%ld\n",op);
            return;
        }
        // else if (op==)
    }
}

// void next(){
//     char token;
//     int token_val;
//     while((token = *src_buf)){
//         ++src_buf;
//         if(token==' ' || token=='\n' || token=='\t') continue;
//         else if(token >= '0' && token <= '9'){
//             token_val = token - '0';
//             if(token_val > 0){
//                 while(*src_buf >= '0' && *src_buf <= '9'){
//                     token_val = token_val*10 + *src_buf++ - '0';
//                 }
//             }else{
//                 if(*src_buf == 'x' || *src_buf == 'X'){
//                     ++src_buf;
//                     while((*src_buf >= '0' && *src_buf <= '9') || (*src_buf >= 'a' && *src_buf <= 'f') || (*src_buf >= 'A' && *src_buf <= 'F')){
//                         token_val = token_val*16 + (*src_buf >= '0' && *src_buf <= '9' ? *src_buf - '0' : (*src_buf >= 'a' && *src_buf <= 'f' ? *src_buf - 'a' + 10 : *src_buf - 'A' + 10));
//                         ++src_buf;
//                     }
//                 }else{
//                     while(*src_buf >= '0' && *src_buf <= '9'){
//                         token_val = token_val*10 + *src_buf++ - '0';
//                 }
//             }
//             return;
            
//             }
//         }else if(token >= 'a' && token <= 'z' || token >= 'A' && token <= 'Z' || token == '_'){
//             // parse identifier
//             while(*src_buf >= 'a' && *src_buf <= 'z' || *src_buf >= 'A' && *src_buf <= 'Z' || *src_buf == '_' || *src_buf >= '0' && *src_buf <= '9'){
//                 ++src_buf;
//             }
//             return;
//         }
//     }
// }
void free_vm(){
    free(text);
    free(data);
    free(stack);
}
void read_src(char * file){
    int fd = open(file, O_RDONLY);
    assert((fd != 0) && "Failed to open source file");
    src_buf = (char *)malloc(MAX_LEN*sizeof(char));
    assert(src_buf != NULL && "Failed to allocate memory");
    size_t n = read(fd,src_buf, MAX_LEN - 1);
    src_buf[n] = '\0';
    close(fd);
}
int main(int argc, char *argv[]) {
    //size of int * = 8
    //size of int = 4
    // printf("%lu\n",sizeof(long));
    if (argc < 2){
        printf("Usage: %s <source_file>\n", argv[0]);
        return 1;
    }
    init_vm();
    int i = 0;
    text[i++] = IMM;
    text[i++] = 10;
    text[i++] = PUSH;
    text[i++] = IMM;
    text[i++] = 20;
    text[i++] = ADD;
    text[i++] = PUSH;
    text[i++] = EXIT;
    read_src(argv[1]);
    vm_run();
    free_vm();
    printf("%s\n",src_buf);
    return 0;

}