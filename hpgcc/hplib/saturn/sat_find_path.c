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

// $Header: /cvsroot/hpgcc/sources/hplib/saturn/sat_find_path.c,v 1.3 2005/05/18 19:27:25 iblank Exp $

#include <hpgcc49.h>





/*!
	\fn		SAT_DIR_NODE *_sat_find_path(char *path)
	\brief	Find the internal directory node for path \b "path"
			
			DON'T CALL EXPLICITLY
*/

SAT_DIR_NODE 
*_sat_find_path(char *path)
{
	char *s,*t,subdir[64];
	int  climb = 0;
	SAT_DIR_NODE *p;
	
	if (! strcmp("HOME",path))
		return _sat_dir_getroot();

	s = path;
	
	if(*s == '/') {
		s++;
		p = _sat_dir_getroot()->child;
	}
	else if(! strncmp("HOME/",s,5)) {
		s = (char *)((unsigned long) s + 5);
		p = _sat_dir_getroot()->child;
	}
	else
		p = _sat_dir_getcwd()->child;
	
	
	while (*s && p) {
		
		if (climb) 
			p = p->child;
		
		if (!p)
			break;
		
		t = subdir;
		while(*s && *s != '/') 
			*t++ = *s++;
		*t = '\0';
		
		
		if (*s == '/') s++; 
			
		if (! strcmp(subdir,".")) continue;
		if (! strcmp(subdir,"..")) {
			if(!(p = p->parent)) 
				break;
			climb = 0; 
			continue;
		}
		
		while(p && strcmp(subdir,p->name)) 
			p = p->sibling;
					
		climb = 1;
	}
	
	return p;
}


