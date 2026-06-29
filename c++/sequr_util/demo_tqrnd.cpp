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

#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
#include <cstring>
#include <cstdlib>
#include <cstdio>
#include <cstdint>
#include <cstddef>
#include <ctime>
#include "qispace_tqrnd.h"

using namespace std;

void print_usage(char *name) {
    std::cout << "Usage: " << name <<" [-h] [--length len] \n";
    std::cout << "\nOptions:\n";
    std::cout << "  -h, --help        Show this help message and exit.\n";
    std::cout << "  --length          Required length of true quantum random string to generate in bytes.\n";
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
            std::cerr << "Unknown option: " << argv[i] << "\n";
            print_usage(argv[0]);
            return 1;
        }
    }

    std::cout << "Demo TQRND operations...\n";

/**
*    Step 1: Create TQRND handle
*/
    std::cout << "Initializing TQRND handle...\n";
    ret = tQrndInit(&qrnd_handle);
    if (ret != 0) {
        std::cout << "Initializing TQRND handle failed, error code = %d\n" << ret << "\n";
        return 1;
    }
    std::cout <<"Success!\n";

/**
*    Step 2: Set up the entropy buffer to write random data
*/
    char *buffer = (char *)malloc(len);
    if (!buffer) {
        std::cout << "Failed to allocate memory for entropy buffer.\n";
        tQrndClose(qrnd_handle);
        return 1;
    }
    memset(buffer, 0, len);

/**
*    Step 3: Generate quantum random data and display
*/
    std::cout << "Generating TQRND...\n";
    ret = tQrndRead(qrnd_handle, buffer, len);
    if (ret != 0) {
        std::cout << "tQrndRead fail, error code = %d\n" << ret << "\n";
        tQrndClose(qrnd_handle);
        free(buffer);
        return 1;
    }
    std::cout << "Success!\n";

    std::cout <<"Generated True Quantum Random Data: ";
    for (i = 0; i < (int)len; i++) {
        printf("%02X", (unsigned char)buffer[i]);
    }
    std::cout << "\n";

/**
*    Step 4: Free TQRND handle  
*/
    ret = tQrndClose(qrnd_handle);
    free(buffer);
    std::cout << "Done!";
    std::cout << "\n--------------------------------------------------------\n\n";
    return (0);
}