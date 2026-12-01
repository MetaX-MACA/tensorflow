/* Copyright (c) 2026 MetaX Integrated Circuits (Shanghai) Co., Ltd. All rights reserved. */

SECTIONS
{
  OVERLAY :
  {
    .mc_fatbin { *(.mc_fatbin) }
  }
}
INSERT AFTER .comment;