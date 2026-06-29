/******************************************************************************
 *
 * Quantropi CONFIDENTIAL
 * ----------------------
 *
 * This file is proprietary code and subject to the terms and conditions
 * defined in the file 'LICENSE', which is part of this source code package.
 *
 * NOTICE:  All information contained herein is, and remains
 * the property of Quantropi Incorporated and its suppliers,
 * if any.  The intellectual and technical concepts contained
 * herein are proprietary to Quantropi Incorporated and its suppliers and
 * may be covered by Canadian, U.S. and Foreign Patents,
 * patents in process, and are protected by trade secret or copyright law.
 * Dissemination of this information or reproduction of this material
 * is strictly forbidden unless prior written permission is obtained
 * from Quantropi Incorporated.
 *
 *****************************************************************************/

/*
 * This demo demonstrates the usage of TQRND API to generate some
 * true quantum random data without any seeds and displays it
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "qispace_tqrnd.h"


void print_usage(char *name) {
    printf("Usage: %s [-h] [--length len]\n", name);
    printf("\nOptions:\n");
    printf("  -h, --help        Show this help message and exit.\n");
    printf("  --length          Required length of true quantum random string to generate in bytes.\n");
}

int main(int argc, char **argv) 
{
    int i, ret = 0;
    size_t len = 256;
    tQrnd_Handle qrnd_handle;

    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            print_usage(argv[0]);
            return 0;
        } else if (strcmp(argv[i], "--length") == 0 && i + 1 < argc) {
            len = atoi(argv[++i]);
        } else {
            printf("Unknown option: %s\n", argv[i]);
            print_usage(argv[0]);
            return 1;
        }
    }

    printf("Demo TQRND operations...\n");

/**
*    Step 1: Create TQRND handle
*/
    printf("Initializing TQRND handle...\n");
    ret = tQrndInit(&qrnd_handle);
    if (ret != 0) {
        printf("Initializing TQRND handle failed, error code = %d\n", ret);
        return 1;
    }
    printf("Success!\n");

/**
*    Step 2: Set up the entropy buffer to write random data
*/
    char *buffer = malloc(len);
    if (!buffer) {
        printf("Failed to allocate memory for entropy buffer.\n");
        tQrndClose(qrnd_handle);
        return 1;
    }
    memset(buffer, 0, len);

/**
*    Step 3: Generate quantum random data and display
*/
    printf("Generating TQRND...\n");
    ret = tQrndRead(qrnd_handle, buffer, len);
    if (ret != 0) {
        printf("tQrndRead fail, error code = %d\n", ret);
        tQrndClose(qrnd_handle);
        free(buffer);
        return 1;
    }
    printf("Success!\n");

    printf("Generated True Quantum Random Data: ");
    for (i = 0; i < (int)len; i++) {
        printf("%02X", (unsigned char)buffer[i]);
    }
    printf("\n");

/**
*    Step 4: Free TQRND handle  
*/
    ret = tQrndClose(qrnd_handle);
    free(buffer);
    printf("Done!");
    printf("\n--------------------------------------------------------\n\n");
    return (0);
}