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

#ifdef DEBUG_ACCESS_L0
	extern ui64 ops;
	bool							adjoint_vf_u;		/* encoding unit u may contain two adjoint prefix fields ( E[u] - B[u] < x00 ).	*/
	#define			Op($)	ops |= 1<<$;	

	#define OpM1		Op(1);						dBUG_5A ("\r>_-_<	x[%lld]: %lld ( 0x%llX )	_>_-_<_	%s line %d\n\t", a, x, x, __FILE__, __LINE__ );	 AvDBUG_PUSH( aString, cS );
	#define OpM3		Op(3);
	#define OpM5		Op(5);		adjoint_vf_u=1;	/* encoding unit u contains two adjoint prefix fields ( E[u] - B[u] < x00 ).	*/
	#define OpM7		Op(7);	if(	adjoint_vf_u ){ 	dBUG_5A( "\r->_<_	x[%lld]: %lld ( 0x%llX )	->_<_	%s line %d\n\t", a, x, x, __FILE__, __LINE__ );	 AvDBUG_PUSH( aString, cS ); } \
							else{					dBUG_5A( "\r_>_<_	x[%lld]: %lld ( 0x%llX )	_>_<_	%s line %d\n\t", a, x, x, __FILE__, __LINE__ );	 AvDBUG_PUSH( aString, cS ); }
	#define OpM9		Op(9);	if(	adjoint_vf_u ){		dBUG_5A( "\r->_<-	x[%lld]: %lld ( 0x%llX )	->_<-	%s line %d\n\t", a, x, x, __FILE__, __LINE__ );	 AvDBUG_PUSH( aString, cS ); } \
							else{					dBUG_5A( "\r_>_<-	x[%lld]: %lld ( 0x%llX )	_>_<-	%s line %d\n\t", a, x, x, __FILE__, __LINE__ );	 AvDBUG_PUSH( aString, cS ); }
	#define OpMe		Op(10);	if(	adjoint_vf_u ){		dBUG_5A( "\r->$  	x[%lld]: %lld ( 0x%llX )	->$ 		%s line %d\n\t", a, x, x, __FILE__, __LINE__ );	 AvDBUG_PUSH( aString, cS ); } \
							else{					dBUG_5A( "\r_>$  	x[%lld]: %lld ( 0x%llX )	_>$ 		%s line %d\n\t", a, x, x, __FILE__, __LINE__ );	 AvDBUG_PUSH( aString, cS ); }
	#define OpM2		Op(2);						dBUG_5A( "\r_>_<-	x[%lld]: %lld ( 0x%llX )	_>_<-	%s line %d\n\t", a, x, x, __FILE__, __LINE__ );	 AvDBUG_PUSH( aString, cS );
	#define OpM4		Op(4);						dBUG_5A("\r->_<- 	x[%lld]: %lld ( 0x%llX )	->_<-	%s line %d\n\t", a, x, x, __FILE__, __LINE__ );	 AvDBUG_PUSH( aString, cS );
	#define OpMx 	Op(0);							dBUG_5A( "\r_!_  	x[%lld]: %lld ( 0x%llX )	_!_  		%s line %d\n\t", a, x, x, __FILE__, __LINE__ );	 AvDBUG_PUSH( aString, cS );
#else
	#define OpM1
	#define OpM3
	#define OpM5
	#define OpM7
	#define OpM9
	#define OpMe
	#define OpM2
	#define OpM4
	#define OpMx
#endif