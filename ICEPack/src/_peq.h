/*	Copyright 2026 Peter Arlen Schmidt

	Licensed under the Apache License, Version 2.0 (the "License");
	you may not use this file except in compliance with the License.
	You may obtain a copy of the License at

	    http://www.apache.org/licenses/LICENSE-2.0

	Unless required by applicable law or agreed to in writing, software
	distributed under the License is distributed on an "AS IS" BASIS,
	WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
	See the License for the specific language governing permissions and
	limitations under the License.
*/
#include	"_ICE.h"
#include	"_AvSEQ.h"
#include "access.h"	
#include "access_extern.h" // includes "EaCx.h"

#include "SwCASE.h"
#include "SwCASE_IC2ABQ.h"

extern ui64 const	unit0x3[		32 ],	unit0x7[		22 ],		unit0xF[		16 ],
				hmask0x3[	32 ],	hmask0x7[	22 ],		hmask0xF[	16 ];


#define	ASSUME_LOC( $ )		if( ea->loc!=$){ printf("\n\n!! it is not safe to assume that ea->loc==(%d) at %s line %d\n\n", $, __FILE__, __LINE__);	ea->loc=$; }

// tested op flags:
//	2025-12-04	1:13PM	0x3BF8010	 11101111111000000000010000

#ifdef DEBUG_ACCESS_L0			//	audit nominal activity
		extern ui64 ops;
		#define OpVn		ops|=1;			cS=sprintf(aString, "\r=|== 		x[%lld]: %lld ( 0x%llX )	=|== 	null boundary between cubes %lld, %lld	line %d\n\t", a, x, x, iC-1, iC, __LINE__ );	 AvDBUG_PUSH( aString, cS );
		#define OpV0		ops|=2;			cS=sprintf(aString, "\r=+|_ 		x[%lld]: %lld ( 0x%llX )	=+|_ 	line %d\n\t", a, x, x, __LINE__  );	 AvDBUG_PUSH( aString, cS );
		#define OpV1		ops|=4;			cS=sprintf(aString, "\r!|+= 		x[%lld]: %lld ( 0x%llX )	!|+= 	line %d\n\t", a, x, x, __LINE__  );	 AvDBUG_PUSH( aString, cS );
		#define OpV2		ops|=8;			cS=sprintf(aString, "\r=|+= 		x[%lld]: %lld ( 0x%llX )	=|+= 	line %d\n\t", a, x, x, __LINE__  );	 AvDBUG_PUSH( aString, cS );
		#define OpV3		ops|=16;			cS=sprintf(aString, "\r=>|_ 		x[%lld]: %lld ( 0x%llX )	=>|_ 	line %d\n\t", a, x, x, __LINE__  );	 AvDBUG_PUSH( aString, cS );
		#define OpV4		ops|=32;			cS=sprintf(aString, "\r=>|= 		x[%lld]: %lld ( 0x%llX )	=>|= 	line %d\n\t", a, x, x, __LINE__  );	 AvDBUG_PUSH( aString, cS );
		#define OpV5		ops|=64;			cS=sprintf(aString, "\r=>|$ 		x[%lld]: %lld ( 0x%llX )	=>|$ 	line %d\n\t", a, x, x, __LINE__  );	 AvDBUG_PUSH( aString, cS );
		#define OpV9		ops|=128;		cS=sprintf(aString, "\r_>|$ 		x[%lld]: %lld ( 0x%llX )	_>|$ 	line %d\n\t", a, x, x, __LINE__  );	 AvDBUG_PUSH( aString, cS );

		#define OpT		ops|=256;		cS=sprintf(aString, "\r=+_= 		x[%lld]: %lld ( 0x%llX )	=+_= 	line %d\n\t", a, x, x, __LINE__  );	 AvDBUG_PUSH( aString, cS );
		#define OpT0  	ops|=0x200;		cS=sprintf(aString, "\r=+== 		x[%lld]: %lld ( 0x%llX )	=+== 	line %d\n\t", a, x, x, __LINE__  );	 AvDBUG_PUSH( aString, cS );
		#define OpV6		ops|=0x400;		cS=sprintf(aString, "\r_+_  		x[%lld]: %lld ( 0x%llX )	_+_  	line %d	icª..icO: %d..%d \n\t", a, x, x, __LINE__ , I[ixª], icO);	 AvDBUG_PUSH( aString, cS );
		#define OpV7		ops|=0x800;		cS=sprintf(aString, "\r_+=  		x[%lld]: %lld ( 0x%llX )	_+=  	line %d\n\t", a, x, x, __LINE__  );	 AvDBUG_PUSH( aString, cS );
		#define OpV8		ops|=0x1000;		cS=sprintf(aString, "\r===  		x[%lld]: %lld ( 0x%llX )	===  	line %d\n\t", a, x, x, __LINE__  );	AvDBUG_PUSH( aString, cS );

		#define OpVu		ops|=0x2000;		cS=sprintf(aString, "\r_>=  		x[%lld]: %lld ( 0x%llX )	_>=  	line %d\n\t", a, x, x, __LINE__  );	AvDBUG_PUSH( aString, cS );
		#define OpTu  	ops|=0x4000;		cS=sprintf(aString, "\r=>=  		x[%lld]: %lld ( 0x%llX )	=>=  	line %d\n\t", a, x, x, __LINE__  );	AvDBUG_PUSH( aString, cS );

		#define OpV_uv	ops|=0x8000;		cS=sprintf(aString, 	"\r_>_==		x[%lld]: %lld ( 0x%llX )	_>_==	line %d\n\t", a, x, x, __LINE__ );	AvDBUG_PUSH( aString, cS );
		#define OpV_u1	ops|=0x10000;	cS=sprintf(aString, 	"\r_-_==  		x[%lld]: %lld ( 0x%llX )	_-_==  	line %d\n\t", a, x, x, __LINE__  );	AvDBUG_PUSH( aString, cS );
		#define OpV_u 	ops|=0x20000;	cS=sprintf(aString,	"\r_-_-=  		x[%lld]: %lld ( 0x%llX )	_-_-=  	line %d\n\t", a, x, x, __LINE__ );	AvDBUG_PUSH( aString, cS );
		#define OpVuvw	ops|=0x40000;	cS=sprintf(aString,	"\r_=-_+_= 	x[%lld]: %lld ( 0x%llX )	_=-_+_= 	line %d\n\t", a, x, x, __LINE__ );	AvDBUG_PUSH( aString, cS );
		#define OpVuv1	ops|=0x80000;	cS=sprintf( aString,	"\r_=-_==		x[%lld]: %lld ( 0x%llX )	_=-_==	line %d\n\t", a, x, x, __LINE__ );	AvDBUG_PUSH( aString, cS );
		#define OpVuv  	ops|=0x100000;	cS=sprintf( aString,	"\r_=-_-= 	x[%lld]: %lld ( 0x%llX )	_=-_-= 	line %d\n\t", a, x, x, __LINE__ );	AvDBUG_PUSH( aString, cS );
		#define OpV_t  	ops|=0x200000;	cS=sprintf( aString,	"\r_-==    	x[%lld]: %lld ( 0x%llX )	_-==    	line %d\n\t", a, x, x, __LINE__ );	AvDBUG_PUSH( aString, cS );
		#define OpVv  	ops|=0x400000;	cS=sprintf( aString,	"\r_=-=   		x[%lld]: %lld ( 0x%llX )	_=-=   	line %d\n\t", a, x, x, __LINE__ );	AvDBUG_PUSH( aString, cS );
		#define OpVmax  	ops|=0x800000;	cS=sprintf( aString,	"\r__>!  		x[%lld]: %lld ( 0x%llX )	__>!  	line %d\n\t", a, x, x, __LINE__ );	AvDBUG_PUSH( aString, cS );
		#define OpVEu 	ops|=0x1000000;	cS=sprintf( aString,	"\r__>$  		x[%lld]: %lld ( 0x%llX )	__>$  	line %d\n\t", a, x, x, __LINE__ );	AvDBUG_PUSH( aString, cS );
		#define OpVEv 	ops|=0x2000000;	cS=sprintf( aString,	"\r_->$  		x[%lld]: %lld ( 0x%llX )	_->$  	line %d\n\t", a, x, x, __LINE__ );	AvDBUG_PUSH( aString, cS );

#else
	#ifdef DEBUG_ACCESS_L0X
		extern ui64 ops=0;
		#define OpVn		ops|=1;			
		#define OpV0		ops|=2;			
		#define OpV1		ops|=4;			
		#define OpV2		ops|=8;			
		#define OpV3		ops|=16;			
		#define OpV4		ops|=32;			
		#define OpV5		ops|=64;			
		#define OpV9		ops|=128;		

		#define OpT		ops|=256;		
		#define OpT0  	ops|=0x200;		
		#define OpV6		ops|=0x400;		
		#define OpV7		ops|=0x800;		
		#define OpV8		ops|=0x1000;		

		#define OpVu		ops|=0x2000;		
		#define OpTu  	ops|=0x4000;		

		#define OpV_uv	ops|=0x8000;		
		#define OpV_u1	ops|=0x10000;	
		#define OpV_u 	ops|=0x20000;	
		#define OpVuvw	ops|=0x40000;	
		#define OpVuv1	ops|=0x80000;	
		#define OpVuv  	ops|=0x100000;	
		#define OpV_t  	ops|=0x200000;	
		#define OpVv  	ops|=0x400000;	
		#define OpVmax  	ops|=0x800000;	
		#define OpVEu	ops|=0x1000000;	
		#define OpVEv	ops|=0x2000000;
	#else
		#define OpVn
		#define OpV0			
		#define OpV1			
		#define OpV2			
		#define OpV3			
		#define OpV4			
		#define OpV5			
		#define OpV9		

		#define OpT		
		#define OpT0		
		#define OpV6		
		#define OpV7		
		#define OpV8		

		#define OpVu		
		#define OpTu		

		#define OpV_uv		
		#define OpV_u1	
		#define OpV_u	
		#define OpVuvw	
		#define OpVuv1	
		#define OpVuv	
		#define OpV_t	
		#define OpVv	
		#define OpVmax	
		#define OpVEu	
		#define OpVEv
	#endif
#endif