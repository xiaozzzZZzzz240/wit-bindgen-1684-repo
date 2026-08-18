// Minimal consumer for this reproduction.
//
// Creates a0 = res0("temres26") and a1 = res0("temres28"), calls
// f(a0, a1) which returns a0 unchanged, then prints get-name() of the
// returned handle.
// Expected output: "temres26". Buggy output under jco: "".
// Under wasmtime the call to f traps with "unknown handle index".
#include "consumer.h"
#include <stdio.h>

bool exports_wasi_cli_run_run(void) {
  // a0 = res0("temres26")
  consumer_string_t name0;
  consumer_string_dup(&name0, "temres26");
  mydefined_min_itf_own_res0_t a0 = mydefined_min_itf_constructor_res0(&name0);

  // a1 = res0("temres28")
  consumer_string_t name1;
  consumer_string_dup(&name1, "temres28");
  mydefined_min_itf_own_res0_t a1 = mydefined_min_itf_constructor_res0(&name1);

  // r = f(a0, a1) — provider returns a0 unchanged and drops the unused a1
  mydefined_min_itf_own_res0_t r = mydefined_min_itf_f(a0, a1);

  // print get-name() of the returned handle; must be "temres26"
  consumer_string_t out;
  mydefined_min_itf_method_res0_get_name(mydefined_min_itf_borrow_res0(r), &out);
  printf("\"%.*s\"\n", (int)out.len, (const char *)out.ptr);
  fflush(stdout);
  return true;
}
