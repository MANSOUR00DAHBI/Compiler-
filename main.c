// main.c

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>

#define PM_STACK_CAPACITY 1024

// Register
typedef int64_t Word;
// arey
typedef struct
{
    Word stack[PM_STACK_CAPACITY];
    size_t stack_size;
    Word ip;
    int halt;
} Pm;
// ENUM
typedef enum
{
    TRAP_OK = 0,
    TRAP_STACK_OVERFLOW,
    TRAP_STACK_UNDREFLOW,
    TRAP_ILLEGAL_INST,
    ERR_DIV_BY_ZERO
} Trap;
typedef enum
{
    INST_PUSH,
    INST_PLUS,
    INST_DIV,
    INST_MINUS,
    INST_MULT,
} Inst_Type;
// STRUCTUER
typedef struct
{
    Inst_Type type;
    Word operand;
} Inst;
// Vertion 0.2
#define MAKE_INST_PUSH(VALUE) {.type = INST_PUSH, .operand = (VALUE)}
#define MAKE_INST_PLUS {.type = INST_PLUS}
#define MAKE_INST_DIV {.type = INST_DIV}
#define MAKE_INST_MULT {.type = INST_MULT}
#define MAKE_INST_MINUS {.type = INST_MINUS}
// Version 0.1
// Inst inst_push(Word operand){
//     return (Inst){
//         .type = INST_PUSH,
//         .operand = operand,
//     };
// }
// Vertion 0.2
// Version 0.1
// Inst inst_plus(void){
//     return (Inst){
//         .type = INST_PLUS
//     };
// }
// FUNCTION
const char *trap_as_cstr(Trap trap)
{
    switch (trap)
    {
    case TRAP_OK:
        return "TRAP_OK";
    case TRAP_STACK_OVERFLOW:
        return "TRAP_STACK_OVERFLOW";
    case TRAP_STACK_UNDREFLOW:
        return "TRAP_STACK_UNDREFLOW";
    case TRAP_ILLEGAL_INST:
        return "TRAP_ILLEGAL_INST";
    case ERR_DIV_BY_ZERO:
        return "ERR_DIV_BY_ZERO";
    default:
        assert(0 && "trap_as_cstr : Unreachable ");
    }
}
const char *inst_type_as_cstr(Inst_Type type)
{
    switch (type)
    {
    case INST_PUSH:
        return "INST_PUSH";
    case INST_PLUS:
        return "INST_PLUS";
    case INST_MINUS:
        return "INST_MINUS";
    case INST_MULT:
        return "INST_MULT";
    case INST_DIV:
        return "INST_DIV";
    default:
        assert(0 && "inst_type_as_cstr : unreachable");
    }
}
Trap pm_execute_inst(Pm *pm, Inst inst)
{
    switch (inst.type)
    {
    case INST_PUSH:
        if (pm->stack_size >= PM_STACK_CAPACITY)
        {
            return TRAP_STACK_OVERFLOW;
        }
        pm->stack[pm->stack_size++] = inst.operand;
        break;
    case INST_PLUS:
        if (pm->stack_size < 2)
        {
            return TRAP_STACK_UNDREFLOW;
        }
        pm->stack[pm->stack_size - 2] += pm->stack[pm->stack_size - 1];
        pm->stack_size -= 1;
        break;
    case INST_MINUS:
        if (pm->stack_size < 2)
        {
            return TRAP_STACK_UNDREFLOW;
        }
        pm->stack[pm->stack_size - 2] -= pm->stack[pm->stack_size - 1];
        pm->stack_size -= 1;
        break;
    case INST_MULT:
        if (pm->stack_size < 2)
        {
            return TRAP_STACK_UNDREFLOW;
        }
        pm->stack[pm->stack_size - 2] *= pm->stack[pm->stack_size - 1];
        pm->stack_size -= 1;
        break;
    case INST_DIV:
        if (pm->stack_size < 2)
        {
            return TRAP_STACK_UNDREFLOW;
        }
        if (pm->stack[pm->stack_size - 1] == 0)
        {
            return ERR_DIV_BY_ZERO;
        }
        pm->stack[pm->stack_size - 2] /= pm->stack[pm->stack_size - 1];
        pm->stack_size -= 1;
        break;
    default:
        return TRAP_ILLEGAL_INST;
    }
    return TRAP_OK;
}

void pm_dump(FILE *stream, const Pm *pm)
{
    fprintf(stream, "[ Stack ] :\n");
    if (pm->stack_size > 0)
    {
        for (size_t i = 0; i < pm->stack_size; i++)
        {
            fprintf(stream, "        %lld \n", pm->stack[i]);
        }
    }
    else
    {
        fprintf(stream, "        [ Empty ] \n");
    }
}
// resivation memory
#define ARRAY_SIZE(xs) (sizeof(xs) / sizeof((xs)[0]))
Pm pm = {0};

Inst program[] = {
    MAKE_INST_PUSH(69),
    MAKE_INST_PUSH(420),
    MAKE_INST_PLUS,
    MAKE_INST_PUSH(42),
    MAKE_INST_MINUS,
    MAKE_INST_PUSH(2),
    MAKE_INST_MULT,
    MAKE_INST_PUSH(0),
    MAKE_INST_DIV,
};
// void version_0_1(){
//     pm_dump(stdout , &pm);
//     pm_execute_inst(&pm ,inst_push(69));
//     pm_dump(stdout ,&pm);
//     pm_execute_inst(&pm ,inst_push(420));
//     pm_dump(stdout ,&pm);
//     pm_execute_inst(&pm ,inst_plus());
//     pm_dump(stdout ,&pm);
// }

int main()
{
    pm_dump(stdout, &pm);
    for (size_t i = 0; i < ARRAY_SIZE(program); ++i)
    {
        printf("%s\n", inst_type_as_cstr(program[i].type));
        Trap trap = pm_execute_inst(&pm, program[i]);
        pm_dump(stdout, &pm);
        if (trap != TRAP_OK)
        {
            fprintf(stderr, "Trap activated : %s \n", trap_as_cstr(trap));
            pm_dump(stderr, &pm);
            exit(1);
        }
    }

    return 0;
}