#include <windows.h>
#include <stdio.h>
#include <wchar.h>
#include "cpu.h"
#include "assembler.h"




int wmain(int argc, wchar_t *argv[]) {
    if (argv[1] == NULL) {
        goto invalid_arguments;
    }

    bool asm_mode = 0;
    bool exec_mode = 0;

    wchar_t filename[100];
    wchar_t output_filename[100];

    wcscpy(output_filename, L"a");
    wcscpy(filename, argv[1]);

    for (int i = 2; i < argc; i++) {
        if (wcscmp(L"-a", argv[i]) == 0) {
            asm_mode = true;
        }
        else if (wcscmp(L"-e", argv[i]) == 0) {
            exec_mode = true;
        }
        else if (wcscmp(L"-o", argv[i]) == 0) {
            if (argv[i + 1] == NULL) goto invalid_arguments;
            wcscpy(output_filename, argv[i + 1]);
        }
    }

    if ((asm_mode && exec_mode) || (!asm_mode && !exec_mode)) {
        goto invalid_arguments;
    }

    if (asm_mode) assemble(filename, output_filename);
    else run(filename);
    return 0;

invalid_arguments:
    printf("ERROR: Failed to read any arguments.\nExpected syntax: 16xPE ./your_filename -a/-e\n"
            "Argument -a assembles the file\nArgument -e executes the file\n"
    );
    return 1;
}