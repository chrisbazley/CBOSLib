/*
 * CBOSLib: Veneer for the OS_ReadMonotonicTime SWI
 * Copyright (C) 2019 Christopher Bazley
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
 */

/* History:
  CJB: 14-Mar-19: Created this source file.
  CJB: 07-May-25: Dogfooding the _Optional qualifier.
  CJB: 28-Sep-26: Preserve the existing timer conversion pending a defined
                  64-bit host representation.
  CJB: 31-Dec-26: Print full-width error numbers.
 */

/* Acorn C/C++ library headers */
#include <inttypes.h>
#include "kernel.h"
#include "swis.h"

/* Local headers */
#include "Internal/CBOSMisc.h"
#include "OSReadTime.h"

_Optional _kernel_oserror *os_read_monotonic_time(int *const time)
{
  assert(time != NULL);

  _kernel_swi_regs regs;
  _Optional _kernel_oserror * const e = _kernel_swi(OS_ReadMonotonicTime,
    &regs, &regs);

  if (e != NULL)
  {
    DEBUGF("ReadTime: SWI returned error %" PRId32 " '%s'\n",
           e->errnum, e->errmess);
  }
  else
  {
    /* The 64-bit host SWI's representation of this timer has not been
       specified; retain the existing int interface and conversion. */
#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable:4244)
#endif
    *time = regs.r[0];
#ifdef _MSC_VER
#pragma warning(pop)
#endif
    DEBUGF("ReadTime: current timer value is %d\n", *time);
  }
  return e;
}
