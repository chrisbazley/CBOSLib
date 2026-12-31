/* CBOSLib host test: preserve error numbers in MessageTrans veneers.
 * Copyright (C) 2026 Christopher Bazley
 */
#undef NDEBUG
#include <assert.h>
#include <stdint.h>
#include <string.h>
#include "kernel.h"
#include "MessTrans.h"
#include "swis.h"

static int32_t expected_number;
static _kernel_oserror error;

_Optional _kernel_oserror *_kernel_swi(int no, _kernel_swi_regs *in, _kernel_swi_regs *out)
{
  assert(no == MessageTrans_ErrorLookup);
  assert(in == out);
  const _kernel_oserror *input = (const void *)in->r[0];
  assert(input->errnum == expected_number);
  assert(strcmp(input->errmess, "Example") == 0);
  error = *input;
  return &error;
}

/* Use the same SWI stub when the library is built with Fortify. */
_Optional _kernel_oserror *pseudokern_swi(int no, _kernel_swi_regs *in,
  _kernel_swi_regs *out, const char *file, unsigned long line)
{
  (void)file;
  (void)line;
  return _kernel_swi(no, in, out);
}

int main(void)
{
  const int32_t numbers[] = {0x80b633, 0x131c3, INT32_MIN, -1};
  for (size_t i = 0; i < sizeof(numbers) / sizeof(numbers[0]); ++i)
  {
    expected_number = numbers[i];
    const _kernel_oserror *e = messagetrans_error_lookup(NULL, numbers[i], "Example", 0);
    assert(e->errnum == numbers[i]);
    assert(strcmp(e->errmess, "Example") == 0);
  }
  return 0;
}
