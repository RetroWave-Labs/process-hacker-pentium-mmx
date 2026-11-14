#include "tests.h"

int __cdecl wmain(int argc, wchar_t *argv[])
{
    NTSTATUS status;

    setvbuf(stdout, NULL, _IONBF, 0);

    status = PhInitializePhLib();
    assert(NT_SUCCESS(status));

    puts("Testing basesup...");
    Test_basesup();
    puts("Testing avltree...");
    Test_avltree();
    puts("Testing format...");
    Test_format();
    puts("Testing util...");
    Test_util();

    return 0;
}
