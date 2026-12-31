/*
 * CBOSLib: Veneer for SWI OS_SpriteOp 8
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
  CJB: 16-Mar-19: Created this source file.
  CJB: 07-May-25: Dogfooding the _Optional qualifier.
  CJB: 16-May-26: Assert that SWI's return values are within range for
                  type int and explicity convert them to that type.
  CJB: 22-May-26: Ensure only void * is converted to intptr_t.
  CJB: 21-Sep-26: Declare SWI registers with an initialiser.
  CJB: 31-Dec-26: Print full-width error numbers.
*/

/* ISO library headers */
#include <inttypes.h>
#include <limits.h>

/* Acorn C/C++ library headers */
#include "kernel.h"
#include "swis.h"

/* Local headers */
#include "OSSpriteOp.h"
#include "Internal/CBOSMisc.h"

_Optional _kernel_oserror *os_sprite_op_read_header(SpriteAreaHeader *const area,
  SpriteAreaHeader *const hdr)
{
  assert(area != NULL);
  assert(hdr != NULL);
  DEBUGF("SprReadHdr: Reading header of sprite area %p to %p\n",
         (void *)area, (void *)hdr);

  _kernel_swi_regs regs = {
    .r = {
      SPRITEOP_USERAREA_SPRNAME + SPRITEOP_READCTRLBLOCK,
      (intptr_t)(void *)area,
    }
  };

  _Optional _kernel_oserror *const e = _kernel_swi(OS_SpriteOp, &regs, &regs);
  if (e == NULL)
  {
    assert(regs.r[2] >= INT_MIN);
    assert(regs.r[2] <= INT_MAX);
    hdr->size = (int)regs.r[2];

    assert(regs.r[3] >= INT_MIN);
    assert(regs.r[3] <= INT_MAX);
    hdr->sprite_count = (int)regs.r[3];

    assert(regs.r[4] >= INT_MIN);
    assert(regs.r[4] <= INT_MAX);
    hdr->first = (int)regs.r[4];

    assert(regs.r[5] >= INT_MIN);
    assert(regs.r[5] <= INT_MAX);
    hdr->used = (int)regs.r[5];

    DEBUGF("SprReadHdr: size %d, count %d, first %d, used %d\n",
           hdr->size, hdr->sprite_count, hdr->first, hdr->used);
  }
  else
  {
    DEBUGF("SprReadHdr: SWI returned error %" PRId32 " '%s'\n",
           e->errnum, e->errmess);
  }
  return e;
}
