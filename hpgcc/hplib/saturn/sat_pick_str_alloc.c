//&<prolog>
//& ****************************************************************************
//&
//& Written by Ingo Blank,  August 2005
//& 
//& Copyright (C) 2004,2005 Ingo Blank
//&
//& ****************************************************************************
//&
//&
//& This file is part of HP-GCC.
//&
//& HP-GCC is free software; you can redistribute it and/or modify
//& it under the terms of the GNU General Public License as published by
//& the Free Software Foundation; either version 2, or (at your option)
//& any later version.
//& 
//& HP-GCC is distributed in the hope that it will be useful,
//& but WITHOUT ANY WARRANTY; without even the implied warranty of
//& MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//& GNU General Public License for more details.
//& 
//& You should have received a copy of the GNU General Public License
//& along with HP-GCC; see the file COPYING. 
//&
//& As a special exception, you may use this file as part of a free software
//& library without restriction.  Specifically, if other files instantiate
//& templates or use macros or inline functions from this file, or you compile
//& this file and link it with other files to produce an executable, this
//& file does not by itself cause the resulting executable to be covered by
//& the GNU General Public License.  This exception does not however
//& invalidate any other reasons why the executable file might be covered by
//& the GNU General Public License.
//&
//& ****************************************************************************
//&</prolog>

// $Header: sat_pick_str_alloc.c , 2005-08-11 03:42:38 , ingo  $


#include <hpgcc49.h>


char
*sat_pick_str_alloc(int level)
{
	
	SAT_STACK_ELEMENT e; 
    
	if(sat_get_stack_element(level,&e) || e.prologue != SAT_DOCSTR)
		return NULL;
	

	int stringChars = (sat_peek_sat_addr(e.addr+5) - 5) / 2; //number of chars in the string
	char *buf = (char *) sys_chkptr(malloc(stringChars+1));
	sat_peek_sat_bytes(buf,e.addr+10,stringChars); //copy the string into our buffer
	buf[stringChars] = '\0';
	
	return buf;
}

