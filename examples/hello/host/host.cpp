//******************************************************************************
// Copyright (c) 2018, The Regents of the University of California (Regents).
// All Rights Reserved. See LICENSE for license details.
//------------------------------------------------------------------------------
#include "edge/edge_call.h"
#include "host/keystone.h"

using namespace Keystone;

// Stable markers so a non-interactive runner (e.g. the integration tee-test)
// can judge the run by exit code and a fixed line rather than scraping output.
#define HELLO_PASS "[HOST] hello.vela: PASS\n"
#define HELLO_FAIL "[HOST] hello.vela: FAIL"

int
main(int argc, char** argv) {
  printf("[HOST] Entering main function of host...\n");

  if (argc < 4) {
    printf(HELLO_FAIL " (usage: %s <eapp> <runtime> <loader>)\n",
           argc > 0 ? argv[0] : "hello");
    return 1;
  }

  Enclave enclave;
  Params params;

  params.setFreeMemSize(256 * 1024);
  params.setUntrustedSize(256 * 1024);

  printf("[HOST] Initializing enclave...\n");
  if (enclave.init(argv[1], argv[2], argv[3], params) != Error::Success) {
    printf(HELLO_FAIL " (enclave init failed)\n");
    return 1;
  }

  enclave.registerOcallDispatch(incoming_call_dispatch);
//  edge_call_init_internals(
//      (uintptr_t)enclave.getSharedBuffer(), enclave.getSharedBufferSize());

  printf("[HOST] Running enclave...\n");
  if (enclave.run() != Error::Success) {
    printf(HELLO_FAIL " (enclave run failed)\n");
    return 1;
  }

  printf(HELLO_PASS);
  printf("[HOST] Terminating host...\n");
  return 0;
}
