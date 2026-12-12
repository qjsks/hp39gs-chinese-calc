//& <prolog>
//& ****************************************************************************
//&
//& Written by Ingo Blank & Claudio Lapilli
//&
//& Copyright (C) 2005 HP-GCC Development Team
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

//& </prolog>

// $Header: /cvsroot/hpgcc/sources/hplib/saturn/sat_dir_split_path.c,v 1.3 2005/05/18 19:27:25 iblank Exp $

#include <hpgcc49.h>





/*!	\fn		void _sat_dir_split_path(char *path,char **dir, char **base)	
	\brief 	Split a pathname into \b dir and \b base components.
			Usually not to be called directly
*/

void
_sat_dir_split_path(char *path,char **dir, char **base)
{
	char *p = path;
	
	*dir = *base = NULL;
	
	while(*p) 
		if (*p++ == '/') goto _l1;
		
	*base = strdup(path);
	return;
	
_l1:
		
	p = (char *)((unsigned long)path + strlen(path) - 1);
	
	while (p >= path && *p != '/') p--;
	if (*p == '/')
		*base = strdup((char *)((unsigned long)p + 1));
	if (p > path) {
		*p = '\0';
		sys_chkptr(*dir = malloc(strlen(path)+1));
		strcpy(*dir,path);
		*p = '/';
	}
	
}
		

