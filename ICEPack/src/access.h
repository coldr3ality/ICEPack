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
#include "_AvMOD.h"
//#define	$izΩ_OVERRUN_STEPWISE	238	//highest value that doesn't trip set precursor #124
#define	$izΩ_OVERRUN_STEPWISE	224
#define	$izΩ_OVERRUN_TRACKWISE	224

#define $void
#define vOK		RW[ v ] = ok;
#define uNUL		RW[ u ] = null;
#define vNUL		RW[ v ] = null;
#define wNUL		RW[ w ] = null;
#define uvNUL	RW[ u ] =	RW[ v ] = null;
#define uDEL		RW[ u ] = del;
#define vDEL		RW[ v ] = del;
#define tMOD	RW[ t ] = mod;
#define uMOD	RW[ u ] = mod;
#define uMOD0	RW[ 0 ] = mod;
#define vMOD	RW[ v ] = mod;
#define wMOD	RW[ w ] = mod;
#define uvMOD	RW[ u ] = RW[ v ] = mod;
#define uNEW 	RW[ u ] = new;
#define vNEW 	RW[ v ] = new;
#define wNEW	RW[ w ] = new;
#define wvRW	RW[ w ] = RW[ v ];
#define uMvN	RW[ u ] = mod;	\
				RW[ v ] = null;

//#define	dBUG_ABLATE
#ifdef	dBUG_ABLATE
	#define dBUGab		if( B[u]==1 ){	dBUG_3A("\r ablation boundary: %lld.%d: %llX\n", 		iC, ic, E[u]-1 );	}			\
						else{		dBUG_4A("\r ablation boundary %lld.%d: %llX..%llX\n", 	iC, ic, E[u]-B[u], E[u]-1 );	}	
	#define dBUGabSTART		dBUG_5A("\n!	ablative region starts at vector v: %d	O/O\xA6[v]: %d/%d\n", v, O[v], Oª[v],	__FILE__, __LINE__);
	#define dBUGabEOD		dBUG_3A("\n!	ablative region extends past end of last cube, #%lld\n", iC,					__FILE__, __LINE__);
	#define dBUGabNONE		dBUG_7A("\n!	no ablative region: (x10: %llX) <= ( ( E[ v: %d ]: %llX ) - (B[v]: %lld): %llX )\n", x10, v, E[v], B[v], Zv, ,		__FILE__, __LINE__);
	#define dBUGabEXT0		dBUG_3A("\n!	ablative region extends past cube #%lld boundary\n", iCº,					__FILE__, __LINE__);
	#define dBUGabEXT1		dBUG_3A("\n!	ablative region extends past cube #%lld+1 boundary: searching...\n", iCº,		__FILE__, __LINE__);
	#define dBUGabiC			dBUG_3A("\n!	ablative region contained in currrent cube #%lld\n",	iC,					__FILE__, __LINE__ );
	#define dBUGabEiC0		dBUG_3A("\n!	ablative region ends in cube #%lld\n",	iC,								__FILE__, __LINE__ );
	#define dBUGabEiC1		dBUG_3A("\n!	ablative region ends in cube #%lld+1\n", iCº,								__FILE__, __LINE__ );
	#define dBUGab_zzC		dBUG_3A("\n!	there is more than one more cube; \n", iCº,								__FILE__, __LINE__ );
	#define dBUGab_zC		dBUG_3A("\n!	cube #%lld is the last cube; switching to epilocal context...\n", iCº,			__FILE__, __LINE__ );
#else
	#define dBUGab
	#define dBUGabSTART
	#define dBUGabEOD
	#define dBUGabNONE
	#define dBUGabEXT0
	#define dBUGabEXT1
	#define dBUGabiC
	#define dBUGabEiC0
	#define dBUGabEiC1
	#define dBUGab_zzC
	#define dBUGab_zC
#endif
enum	opStat	{null,	del,		ok,		mod,	new		};

//	#define	DEBUG_ALPHA
#ifdef		DEBUG_ALPHA
	#define RT		dBUG_2A("\n	return 			%s	line %d\n",		__FILE__, __LINE__ );
	#define BR		dBUG_2A("\n	break 			%s	line %d\n",		__FILE__, __LINE__ );
	#define GI		dBUG_2A("\ngoto _inter 		%s	line %d\n",	 	__FILE__, __LINE__ );
	#define GE		dBUG_2A("\ngoto _epiloc		%s	line %d\n",	 	__FILE__, __LINE__ );
	#define GcE		dBUG_2A("\ngoto _co_epiloc		%s	line %d\n",	 	__FILE__, __LINE__ );
	#define GdE		dBUG_2A("\ngoto _de_epiloc		%s	line %d\n",	 	__FILE__, __LINE__ );
	#define GS		dBUG_2A("\ngoto _search		%s	line %d\n",	 	__FILE__, __LINE__ );
	#define GL		dBUG_2A("\ngoto _loca  		%s	line %d\n",	 	__FILE__, __LINE__ );
	#define GA		dBUG_2A("\ngoto _ante 		%s	line %d\n",	 	__FILE__, __LINE__ );
	#define AL		dBUG_2A("\ngoto _anteloc		%s	line %d\n",	 	__FILE__, __LINE__ );
	#define GIa		dBUG_2A("\ngoto _intra  		%s	line %d\n",	 	__FILE__, __LINE__ );
	#define GV		dBUG_2A("\ngoto _intra_v		%s	line %d\n",	 	__FILE__, __LINE__ );
	#define GX		dBUG_2A("\ngoto _next_x		%s	line %d\n",	 	__FILE__, __LINE__ );
	#define GN		dBUG_2A("\ngoto _next_a		%s	line %d\n",	 	__FILE__, __LINE__ );
	#define GSv		dBUG_2A("\ngoto _sv_commit	%s	line %d\n",	 	__FILE__, __LINE__ );
	#define GSt		dBUG_2A("\ngoto _start		%s	line %d\n",	 	__FILE__, __LINE__ );
	#define G0		dBUG_2A("\ngoto _exit_0		%s	line %d\n",	 	__FILE__, __LINE__ );
	#define G1		dBUG_2A("\ngoto _exit_1		%s	line %d\n",	 	__FILE__, __LINE__ );
	#define G2		dBUG_2A("\ngoto _exit_2		%s	line %d\n",		__FILE__, __LINE__ );
	#define G$($SYM)	dBUG_3A("\ngoto \"%s\"		%s	line %d\n", #$SYM,__FILE__, __LINE__ );
#else
	#define RT
	#define BR
	#define GI
	#define GE
	#define GcE
	#define GdE
	#define GS
	#define GL
	#define GA
	#define AL
	#define GIa
	#define GV
	#define GX
	#define GN
	#define GSv
	#define GSt
	#define G0
	#define G1
	#define G2
	#define G$($SYM)
#endif

#ifdef DEBUG_ACCESS_L0			//	audit nominal activity
//set
	#define Op0		cS=sprintf(aString, "\r=+|_	x[%lld]: %lld ( 0x%llX )	cube #%lld ic#%d 	u=%d	=+|_ 	\n\t", a, x, x, iC, ic, u );	AvDBUG_PUSH( aString, cS );
	#define Op1 		cS=sprintf(aString, "\r!|+=	x[%lld]: %lld ( 0x%llX )	cube #%lld ic#%d	u=%d	!|+= 	\n\t", a, x, x, iC, ic, u );	AvDBUG_PUSH( aString, cS );
	#define Op2		cS=sprintf(aString, "\r=|+=	x[%lld]: %lld ( 0x%llX )	cube #%lld ic#%d	u=%d	=|+= 	\n\t", a, x, x, iC, ic, u );	AvDBUG_PUSH( aString, cS );
	#define Op3		cS=sprintf(aString, "\r=+|$	x[%lld]: %lld ( 0x%llX )	cube #%lld ic#%d	u=%d	=+|$ 	\n\t", a, x, x, iC, ic, u );	AvDBUG_PUSH( aString, cS );
	#define Op4		cS=sprintf(aString, "\r=+_ 	x[%lld]: %lld ( 0x%llX )	cube #%lld ic#%d	u=%d	=+_  	\n\t", a, x, x, iC, ic, u );	AvDBUG_PUSH( aString, cS );
	#define Op5		cS=sprintf(aString, "\r=+= 	x[%lld]: %lld ( 0x%llX )	cube #%lld ic#%d	u=%d	=+=  	\n\t", a, x, x, iC, ic, u );	AvDBUG_PUSH( aString, cS );
	#define Op6		cS=sprintf(aString, "\r_+_	x[%lld]: %lld ( 0x%llX )	cube #%lld ic#%d	u=%d	_+_  	\n\t", a, x, x, iC, ic, u );	AvDBUG_PUSH( aString, cS );
	#define Op7		cS=sprintf(aString, "\r_+=	x[%lld]: %lld ( 0x%llX )	cube #%lld ic#%d	u=%d	_+=  	\n\t", a, x, x, iC, ic, u );	AvDBUG_PUSH( aString, cS );
	#define Op8		cS=sprintf(aString, "\r===	x[%lld]: %lld ( 0x%llX )	cube #%lld ic#%d	u=%d	===  	\n\t", a, x, x, iC, ic, u );	AvDBUG_PUSH( aString, cS );
	#define Op9		cS=sprintf(aString, "\r=|==	x[%lld]: %lld ( 0x%llX )	=|==  	\n\t", a, x, x );	 AvDBUG_PUSH( aString, cS );
	#define Op10 	cS=sprintf(aString, "\r=!= 	x[%lld]: %lld ( 0x%llX )	=!=   	\n\t", a, x, x );	 AvDBUG_PUSH( aString, cS );
	#define OpEu		cS=sprintf(aString, "\r$=+	x[%lld]: %lld ( 0x%llX )	cube #%lld ic#%d	u=%d	$=+  	\n\t", a, x, x, iC, ic, u );	AvDBUG_PUSH( aString, cS );
	#define OpEv		cS=sprintf(aString, "\r$_+	x[%lld]: %lld ( 0x%llX )	cube #%lld ic#%d	u=%d	$_+  	\n\t", a, x, x, iC, ic, u );	AvDBUG_PUSH( aString, cS );
//unset
	#define OpA0	cS=sprintf(aString, "\r=|x=	x[%lld]: %lld ( 0x%llX )	=|x=  	! ! ! A==0 ic#%d cube #%lld \n\t",	a, x, x, ic, iC	); AvDBUG_PUSH( aString, cS );
	#define OpB0	cS=sprintf(aString, "\r=|x!	x[%lld]: %lld ( 0x%llX )	=|x=  	! ! ! B==0 ic#%d cube #%lld \n\t",	a, x, x, ic, iC	); AvDBUG_PUSH( aString, cS );
	#define OpA		cS=sprintf(aString, "\r=x|_ 	x[%lld]: %lld ( 0x%llX )	=x|_   	\n\t", a, x, x );  AvDBUG_PUSH( aString, cS );
	#define OpAz		cS=sprintf(aString, "\r=x|$ 	x[%lld]: %lld ( 0x%llX )	=x|$  	\n\t", a, x, x );	 AvDBUG_PUSH( aString, cS );
	#define OpB		cS=sprintf(aString, "\r_x|_ 	x[%lld]: %lld ( 0x%llX )	_x|_   	\n\t", a, x, x );  AvDBUG_PUSH( aString, cS );
	#define OpBz		cS=sprintf(aString, "\r_x|$ 	x[%lld]: %lld ( 0x%llX )	_x|$  	\n\t", a, x, x );	 AvDBUG_PUSH( aString, cS );
	#define OpZ		cS=sprintf(aString, "\r|x|_ 	x[%lld]: %lld ( 0x%llX )	|x|_   	\n\t", a, x, x );  AvDBUG_PUSH( aString, cS );
	#define OpZz		cS=sprintf(aString, "\r|x|$ 	x[%lld]: %lld ( 0x%llX )	|x|$  	\n\t", a, x, x );	 AvDBUG_PUSH( aString, cS );
	#define OpC		cS=sprintf(aString, "\r=x= 	x[%lld]: %lld ( 0x%llX )	=x=  	\n\t", a, x, x );	 AvDBUG_PUSH( aString, cS );
	#define OpD 		cS=sprintf(aString, "\r=x_ 	x[%lld]: %lld ( 0x%llX )	=x_  	\n\t", a, x, x );	 AvDBUG_PUSH( aString, cS );
	#define OpDz		cS=sprintf(aString, "\r=x|$ 	x[%lld]: %lld ( 0x%llX )	=x|$  	\n\t", a, x, x );	 AvDBUG_PUSH( aString, cS );
	#define OpE		cS=sprintf(aString, "\r_x= 	x[%lld]: %lld ( 0x%llX )	_x=  	\n\t", a, x, x );	 AvDBUG_PUSH( aString, cS );
	#define OpF		cS=sprintf(aString, "\r_x_ 	x[%lld]: %lld ( 0x%llX )	_x_  	\n\t", a, x, x );	 AvDBUG_PUSH( aString, cS );
	#define OpX		cS=sprintf(aString, "\r___	x[%lld]: %lld ( 0x%llX )	___   	\n\t", a, x, x );	 AvDBUG_PUSH( aString, cS );
	#define OpH		cS=sprintf(aString, "\r_!_ 	x[%lld]: %lld ( 0x%llX )	_!_   	\n\t", a, x, x );	 AvDBUG_PUSH( aString, cS );
#else
//set
	#define Op0
	#define Op1 
	#define Op2
	#define Op3
	#define Op4
	#define Op5
	#define Op6
	#define Op7
	#define Op8
	#define Op9
	#define Op10
	#define OpEu
	#define OpEv
//unset
	#define OpA0
	#define OpB0
	#define OpA
	#define OpAz
	#define OpB
	#define OpBz
	#define OpZ
	#define OpZz
	#define OpC 
	#define OpD
	#define OpDz
	#define OpE
	#define OpF
	#define OpX
	#define OpH
	#define OpS1
#endif

#ifdef		DEBUG
	#define	DEBUG_MxRESET	if( ixª!=0xFFF) printf("\r!	MxRESET called while SvCOMMIT pending!	%s line %d\n", __FILE__, __LINE__ );
#else						
	#define	DEBUG_MxRESET
#endif
/*		MxINIT zeroes the byte ranges within the Oª[] and RW[] arrays which are partitioned for the current context ID.
		Oª[] is of type (short), and RW[] is of type (unsigned char).  
		*/
		
#define MxINIT	for( izΩ =0x1F8;						izΩ >	0xF8;	izΩ-=8 ){  *( (ui64*) (Oª +izΩ ) ) =0;	} \
				for( ;								izΩ >=	0;		izΩ-=8 ){  *( (ui64*) (Oª +izΩ ) ) =0;	*( (ui64*) (RW +izΩ ) ) =0; } izΩ=-1;	ixª=0xFFF;

#define MxINIT¹	for( izΩ =( tº<< 1) &0xFFFFFFFFFFFFFFF8;	izΩ >	tº;		izΩ-=8 ){  *( (ui64*) (Oª +izΩ ) ) =0;	} \
				for( ;								izΩ >=	uº;		izΩ-=8 ){  *( (ui64*) (Oª +izΩ ) ) =0;	*( (ui64*) (RW +izΩ ) ) =0; } izΩ=uº-1;	ixª=0xFFF;


#define MxRESET	for( izΩ =( izΩ<< 1) &0xFFFFFFFFFFFFFFF8;	izΩ >	0xF8;	izΩ-=8 ){  *( (ui64*) (Oª +izΩ ) ) =0;	} \
				for( ;								izΩ >=	0;		izΩ-=8 ){	*( (ui64*) (Oª +izΩ ) ) =0;	*( (ui64*) (RW +izΩ ) ) =0; } izΩ=-1;	DEBUG_MxRESET;

#define MxRESET¹	for( izΩ =( izΩ<< 1) &0xFFFFFFFFFFFFFFF8;	izΩ >	tº;		izΩ-=8 ){  *( (ui64*) (Oª +izΩ ) ) =0;	} \
				for( ;								izΩ >=	uº;		izΩ-=8 ){	*( (ui64*) (Oª +izΩ ) ) =0;	*( (ui64*) (RW +izΩ ) ) =0; } izΩ=uº-1;	DEBUG_MxRESET;


#ifdef DEBUG_ACCESS_L1X			//	audit nominal activity verbosely
	#define dBUGinit_mx			_init_mx( izΩ, inª, ixH);
	#define dBUG_ReICEΩz( $v )													cS=sprintf(aString, "\nReICEΩz( %d ) line %d\n", $v, __LINE__);						AvDBUG_PUSH( aString, cS );
							/*	if( (ui08*) cubeΩ != (ui08*) SvPVbyte_nolen( svΩ ) ){	cS=sprintf(aString, "\nReICEΩz( %d ): cubeΩ [was] out of sync with svΩ!\n", $v );			AvDBUG_PUSH( aString, cS );\
																			cubeΩ= (ui08*) SvPVbyte_nolen( svΩ );	\
																			}	*/
	#define dBUG_TRUNC				cS=sprintf( aString, "\n>>	[TRUNC]	iC: %lld	ix\xA7: %d\n	oC: %d\n	oc/iz\xEA: %d/%d\n	%s line %d\n\n",	\
																	iC,		ixº,			oC,		oc, 	izΩ,				__FILE__, __LINE__ );	 AvDBUG_PUSH( aString, cS);
	#define dBUG_TRACK				cS=sprintf( aString, "\n>>	[TRACK]	iC: %lld	ix\xA7: %d\n	oC: %d\n	oc/iz\xEA: %d/%d\n	%s line %d\n\n",	\
																	iC,		ixº,			oC,		oc, 	izΩ,				__FILE__, __LINE__ );	 AvDBUG_PUSH( aString, cS);
	#define dBUG_RACK				cS=sprintf( aString, "\n>>	[RACK]	iC: %lld	ix\xA7: %d\n	oC: %d\n	oc/iz\xEA: %d/%d\n	%s line %d\n\n",	\
																	iC,		ixº,			oC,		oc, 	izΩ,				__FILE__, __LINE__ );	 AvDBUG_PUSH( aString, cS);
#else
	#define dBUGinit_mx
	#define dBUG_ReICEΩz( $v )
	#define dBUG_TRUNC
	#define dBUG_TRACK
	#define dBUG_RACK
#endif

/*	MAIN VECTOR MAP OVERFLOW PROTECTION	*/
#ifdef		DEBUG_SvCOMMIT_ARCHX
	#define	dBUG_OVERRUN	if( izΩ >254 )	{ dBUG_3A("\n!	(iz\xEA: %d) >= 255:	overrun protection threshold[s] are too low!	%s line %d \n\n", izΩ, __FILE__, __LINE__); }
#else
	#define	dBUG_OVERRUN
#endif
#ifdef		DEBUG_SvCOMMIT_L0X
	#define	dBUG_SOFT_FLUSH(	$MAX ){ dBUG_4A("\n	(iz\xEA: %d) >= %d:	vmap soft-flushed...	%s line %d\n", izΩ, $MAX, __FILE__, __LINE__);	dBUG_OVERRUN; }
	#define	dBUG_HARD_FLUSH(	$MAX ){ dBUG_4A("\n	(iz\xEA: %d) >= %d:	vmap hard-flushed...	%s line %d\n", izΩ, $MAX, __FILE__, __LINE__);	dBUG_OVERRUN; }
#else
	#define	dBUG_SOFT_FLUSH(	$MAX )
	#define	dBUG_HARD_FLUSH(	$MAX )
#endif
/*		izΩ_SOFT_RESET(			$MAX )	*/
#define	izΩ_SOFT_RESET(			$MAX ) \
	if(	izΩ >= $izΩ_OVERRUN_STEPWISE )	{	SvCOMMIT;												dBUG_SOFT_FLUSH($izΩ_OVERRUN_STEPWISE);	\
											if( iSV >254 )	{	dBUG_2A("\n~	HARDENED RESET %s line %d\n", __FILE__, __LINE__ );	\
															_av_commit();	INIT_AvCOMMIT;	goto _start;	\
														}	\
											lo = iC;	hi = nC;	iC = ( lo+hi )>>1;				goto _search;	\
										}
/*		izΩ_SOFT_OVERRUN_PROTECT( $MAX )	*/
#define	izΩ_SOFT_OVERRUN_PROTECT( $MAX ) izΩ_SOFT_RESET(			$MAX ) \

/*		izΩ_SOFT_RESET_EA(		$MAX, $RV )	*/
#define	izΩ_SOFT_RESET_EA(		$MAX, $RV ) \
	if(	izΩ >= $izΩ_OVERRUN_STEPWISE )	{	SvCOMMIT;															dBUG_SOFT_FLUSH(	$MAX);	\
											if( iSV >254 )	{	_av_commit();	INIT_AvCOMMIT;	ea->loc=1; RT	return $RV;	\
															dBUG_2A("\n~	HARDENED RESET %s line %d\n", __FILE__, __LINE__ );	\
														}	\
											lo = iC;	hi = nC;	iC = ( lo+hi )>>1;				ea->loc=4;RT	return $RV;	\
										}
/*		izΩ_HARD_RESET(			$MAX, $RV )	*/
#define	izΩ_HARD_RESET(			$MAX, $RV ) \
	if(	izΩ >= $izΩ_OVERRUN_TRACKWISE )	{	SvCOMMIT;																	dBUG_HARD_FLUSH(	$MAX );	\
										if( za != a )	{	x = ARG( ++a );				\
													if( dsc || rSeqIns[0] || rSeqCut[0] )	{	_av_commit();	INIT_AvCOMMIT;	\
																				}	goto _start;	\
										}else		if( dsc || rSeqIns[0] || rSeqCut[0] )		_av_commit();				RT	return $RV;		\
										}

/*		izΩ_HARD_RESET_EA(		$MAX, $RV ) */
#define	izΩ_HARD_RESET_EA(		$MAX, $RV ) \
	if(	izΩ >= $izΩ_OVERRUN_TRACKWISE )	{	SvCOMMIT;														dBUG_HARD_FLUSH(	$MAX );	\
											if( dsc || rSeqIns[0] || rSeqCut[0] )	{	_av_commit();	INIT_AvCOMMIT;		\
																		}				ea->loc=1; RT	return $RV;	\
										}
/*		izΩ_HARD_OVERRUN_PROTECT_EA($MAX, $RV )	*/
#define	izΩ_HARD_OVERRUN_PROTECT_EA($MAX, $RV )		izΩ_HARD_RESET_EA(		$MAX, $RV )

/*		izΩ_HARD_RESET_EPI(		$MAX, $RV ) 	*/
#define	izΩ_HARD_RESET_EPI(		$MAX, $RV ) \
	if(	izΩ >= $izΩ_OVERRUN_TRACKWISE )	{	O[	v	]=oC+CS-16;												dBUG_HARD_FLUSH(	$MAX );	\
											Oª[	v+1	]=Oª[ v ]+L[ v ];			ReICEuOx( u, v );		MkOutZ(0);	\
											if( bal_iC && iCª!=iC ) _sv_commit_nx();  else _sv_commit_1x();	ixª=0xFFF;		\
											if( za != a )	{	x = ARG( ++a );				\
															if( dsc || rSeqIns[0] || rSeqCut[0] )	{	_av_commit();	INIT_AvCOMMIT;	\
																						}								goto _start;	\
											}else			if( dsc || rSeqIns[0] || rSeqCut[0] )		_av_commit();				RT	return $RV;		\
										}

/*		izΩ_HARD_OVERRUN_PROTECT_EPI( $MAX, $RV )	*/
#define	izΩ_HARD_OVERRUN_PROTECT_EPI( $MAX, $RV )	izΩ_HARD_RESET_EPI(		$MAX, $RV )

/*		izΩ_HARD_RESET_EA_EPI(	$MAX, $RV ) */
#define	izΩ_HARD_RESET_EA_EPI(	$MAX, $RV ) \
	if(	izΩ >= $izΩ_OVERRUN_TRACKWISE )	{	O[	v	]=oC+CS-16;															dBUG_HARD_FLUSH(	$MAX );	\
											Oª[	v+1	]=Oª[ v ]+L[ v ];			ReICEuOx( u, v );				MkOutZ(0);		\
											if( bal_iC && iCª!=iC ) _sv_commit_nx();  else _sv_commit_1x();			ixª=0xFFF;			\
															if( dsc || rSeqIns[0] || rSeqCut[0] )	{	_av_commit();	INIT_AvCOMMIT;	\
																						}	ea->loc=1;				RT	return $RV;	\
										}
/*		izΩ_HARD_RESET_EA¹_EPI(	$MAX, $RV ) */
#define	izΩ_HARD_RESET_EA¹_EPI(	$MAX, $RV ) \
	if(	izΩ >= $izΩ_OVERRUN_TRACKWISE )	{	O[	v	]=oC+CS-16;															dBUG_HARD_FLUSH(	$MAX );	\
											Oª[	v+1	]=Oª[ v ]+L[ v ];			ReICEuOx( u, v );				MkOutZ(0);		\
											if( bal_iC && iCª!=iC ) _sv_commit_nx_ea( ea);  else _sv_commit_1x_ea( ea); ixª=0xFFF;		\
															if( dsc || rSeqIns[0] || rSeqCut[0] )	{	_av_commit();	INIT_AvCOMMIT;	\
																						}	ea->loc=1;				RT	return $RV;	\
										}
/*		izΩ_HARD_OVERRUN_PROTECT_EA_EPI( $MAX )		*/
#define	izΩ_HARD_OVERRUN_PROTECT_EA_EPI( $MAX )	izΩ_HARD_RESET_EA_EPI(	$MAX, $RV )

#ifdef DEBUG_SvCOMMIT_ARCH
	#define dBUG_ixM			if( ixª >=255 ){		if( ixª >ixª_overflow_peak)	ixª_overflow_peak = ixª; \
											dBUG_3A( "\r!MkIn	\10	(ix\xA6: %d) overflows vmap partition 0 max: %d	highest overflow: %d\n", ixª, 255, ixª_overflow_peak ); }
	#define dBUG_izM			if( izª >=255 ){		if( izª >izª_overflow_peak)	izª_overflow_peak = izª; \
											dBUG_3A( "\r!MkOut	(iz\xA6: %d) overflows vmap partition 0 max: %d	highest overflow: %d\n", izª, 255, izª_overflow_peak ); }
#else
	#define dBUG_ixM
	#define dBUG_izM
#endif
#ifdef DEBUG_SvCOMMIT_L0
	#define dBUG_MkIn		dBUG_ixM	dBUG_3A( "\r^MkIn  		%s line: %d	ix\xA6 %d \n",						__FILE__, __LINE__, ixª );	
	#define dBUG_MkOut($N)	dBUG_izM	dBUG_6A( "\r^MkOut(%d) 	%s line: %d	iz\xA6 %d	iCO: %lld	icO: %d\n", $N,	__FILE__, __LINE__, izª, iCO, icO );
#else
	#define dBUG_MkIn		dBUG_ixM
	#define dBUG_MkOut($N)	dBUG_izM
#endif


#define MkIn			ixª	= u;										/*	iCª	= iC;	*/	dBUG_MkIn;
#define MkOut($N)	izª=u;	inª=v;	ixH=v; /*	icH=ic+1;	*/	icO = ic;		iCO	= iC;		dBUG_MkOut($N);
#define MkOut_($N)	izª=u-1;	inª=u;	ixH=v; /*	icH=ic+1;	*/	icO = ic;		iCO	= iC;		dBUG_MkOut($N);
#define MkOutZ($N)	izª=u;	inª=v;	ixH=v; /*	icH=ic+1;	*/	icO = zc;		iCO 	= iC;		dBUG_MkOut($N);

#ifdef		DEBUG_ACCESS_L2
	#define	dBUG_LOCUS( $NAME)		if( AvFILLp( avICE ) >-1 && iC>-1 && iC <= AvFILLp( avICE ) && SvPOK( *(AvARRAY( avICE )+iC ) ) && SvCUR( *(AvARRAY( avICE )+iC ) ) >=16){	\
											Ec = *Edge( SvPVbyte_nolen( *( AvARRAY( avICE ) +iC ) ) );	\
									}else{	Ec = 0xBAD;	}	\
										cS =	sprintf( aString,		"\n<%-16s>	cubes %3lld..%-3lld	ic/zc: %d/%d	*Edge( cube ): %-5llu ( 0x%llX) 	x: %5llu ( 0x%llX )	 in %s line %d\n\t",		\
																#$NAME,	iCª, iC,			ic, zc,		Ec, Ec,						x,		x,		__FILE__, __LINE__ );	\
																				AvDBUG_PUSH( aString, cS );
	#define	dBUG_LOCUS_CLOSE(	$NAME )	cS=sprintf( aString, "\n\t	</%-16s>\n", #$NAME);	AvDBUG_PUSH( aString, cS );

	#define		dBUG_ReLOC(		$NAME )	dBUG_LOCUS(		$NAME )
	#define		dBUG_ReLOC_CLOSE(	$NAME )	dBUG_LOCUS_CLOSE(	$NAME )
#else
	#define		dBUG_LOCUS(		$NAME )
	#define		dBUG_LOCUS_CLOSE(	$NAME )
	#define		dBUG_ReLOC(		$NAME )
	#define		dBUG_ReLOC_CLOSE(	$NAME )
#endif

#ifdef		DEBUG_ACCESS_L2X
	#define		dBUG_CoLOC(		$NAME )	dBUG_LOCUS(		$NAME )
	#define		dBUG_CoLOC_CLOSE(	$NAME )	dBUG_LOCUS_CLOSE(	$NAME )
#else
	#define		dBUG_CoLOC(		$NAME )
	#define		dBUG_CoLOC_CLOSE(	$NAME )
#endif

#define dBUG_CSo	if( oC<16){	cS=sprintf( aString, lightning ); cS+=sprintf( aString+cS, "\n oC< 16: %d at %s line %d\n\n", oC, __FILE__, __LINE__ );	AvDBUG_PUSH( aString, cS); }


/*		LOCUS OPERANDI
		Latin macro names ending in "LOC" focus all operational variables on cube #iC and seek opscope [u, v] for argument x.

					In tandem (usually), these initialize an "interlocal" operation between two "cubes" (opaque data blocks):
	ANTELOC:		Initialize left-hand  vector [u]	at the  end  of	SvPVbyte( *( AvARRAY( avICE ) +iC  	)... )
	INTERLOC:		Initialize right-hand vector [v]	at the start of	SvPVbyte( *( AvARRAY( avICE ) +iC+1	)... )

	CoANTELOC,
	ReINTERLOC:		Conversely, these re-position and continue an already-initialized cube run to do the same for the next argument.

	INTRALOC		Initialize vectors [u, v] on the two adjacent cycla within a given cube which might need to be modified for arg (x).
	CoINTRALOC		Re-position vectors [u,v] likewise for the next argument, when it is also within the current cube.

	EPILOC			Focus on cube zC (the last cube) and position left-hand vector [u] at the end to append remaining args.
	CoEPILOC		Does the same thing, but continuing an already active cube run rather than initializing a new one.

	PRIMOLOC		Does the same thing as INTRALOC, but specifically for cube #0.

	ABLOC			locus of removal  / ablasion.
	TRALOC [unused]	threshold-crossing locus
	
	*/
#ifdef DEBUG_ACCESS_L2XX
	#ifdef DEBUG_ACCESS_L0
		#define dBUG_ƒSUB( $case )	ƒloc= $case;	 cS = sprintf( aString, "\n	\x9FSUB: %d\n", $case );	AvDBUG_PUSH( aString, cS );
	#else
		#define dBUG_ƒSUB( $case )				 cS = sprintf( aString, "\n	\x9FSUB: %d\n", $case );	AvDBUG_PUSH( aString, cS );
	#endif
	#define dBUG_RT0		cS = sprintf( aString, "\rRUN_iC: TRACK	\10	\10	%s line %d\n", __FILE__, __LINE__ );	AvDBUG_PUSH( aString, cS ); 
	#define dBUG_RT1		cS = sprintf( aString, "\rRUN_iC: MkIn+TRACK	%s line %d\n", __FILE__, __LINE__ );	AvDBUG_PUSH( aString, cS ); 
	#define dBUG_RT2		cS = sprintf( aString, "\rRUN_iC: RACK       	\10	%s line %d\n", __FILE__, __LINE__ );	AvDBUG_PUSH( aString, cS ); 

#else
	#ifdef DEBUG_ACCESS_L0
		#define dBUG_ƒSUB( $case )	ƒloc= $case;
	#else
		#define dBUG_ƒSUB( $case )
	#endif
	#define dBUG_RT0
	#define dBUG_RT1
	#define dBUG_RT2
#endif

/*	2026-12-16
	Today I am refining the rebalancing algorithm, which has been stable for some time.
	Main buffer overflow potential is checked after every operation advances ++izΩ, and before TRACK_iC or RUN_iC.
	There are separate threshold values for izΩ which would trigger a buffer flush and reset the inner loop for each of those,
	because the former advances izΩ one at a time, while the latter advances it by a whole cube at once.

	There is still no overflow protection implemented for the "reflow schedule" buffer of _av_commit(), but I was theorizing earlier...
	the absolute maximums should be the same as for the vector map buffer, but there is one catch..
	when we perform a soft reset versus a hard reset, only the vector map is flushed (not the reflow schedule).
	Thus, it is necessary to check schedule capacity before proceeding with any soft reset.
	
	I've eliminated two tracking variables (xc and ocª), preparing to widen the buffer to allow for up to 22 concurrent iterators.
	I decided against packaging the buffer as a struct; I'm going to keep it a global series of arrays, even though -O2 or -O3
	would probably do whatever was best with that struct anyway, I don't want all of those innumerable accesses going through a pointer.
	
	*/
/*		RACK_iC			re-initialize vector map tracking coordinates to align with the next cube— possibly the first in a run	*/
#define	RACK_iC		/*¿	bal_iC=0;	?*/	oc=	0;									oC =	16;	\
		I[ v ] =I[ u ] =0;				ixº=	izΩ+1;		izΩ	+= zc +1;			iCª = iC;				dBUG_RACK

/*		TRACK_iC		advance vector map tracking coordinates to align with the next cube— creating or extending a run	*/
#define	TRACK_iC		bal_iC=1; 	oc+=zc +1;								oC += CSΩ -	16;			\
												izΩ	+= zc +1;								dBUG_TRACK



/*		RUN_iC			RACK or TRACK, keeping unmodified cubes trimmed off the start of the cube run.				*/
#define	RUN_iC	\
		if(		ixª!=0xFFF )	{							TRACK_iC;	O[ v ] =oC;	dBUG_RT0	}	\
		else if(	RW[ u ] >ok )	{	MkIn;	ReICEuO( u, v );	TRACK_iC;	O[ v ] =oC;	dBUG_RT1	}	\
		else					{							RACK_iC;		O[ v ] =16;	dBUG_RT2	}	

#define	ReABLOC																		dBUG_ReLOC(  ReABLOC )	\
 		ic=-1;			cube = SvPVbyte(						sv	= *(++	iC +Aº ),	CS	);				\
		pq	=			cube +16;														\
		zc	=	zcOf(	cube	);														dBUG_ReLOC_CLOSE( ReABLOC )	\

#define	ReABLOC_nocube																	dBUG_ReLOC( ReABLOC_nocube )	\
		ic=-1;									CS = SvCUR(	sv	= *(++	iC +Aº ) );		\
		pq	=			cube +16;														\
		zc	=	zcOf(	cube	);														dBUG_ReLOC_CLOSE( ReABLOC_nocube )

#define	PRIMOLOC		/*	Vectors [u, v] intralocate cube 0							*/	\
	/*	MxRESET; */	cubeΩ =	nube;						CS = SvCUR(	sv=*Aº );		oC	= 16;					\
		zcΩ = -1;				CSΩ=16;		svΩ=NULL; 							iC=	iCª	= 0;	dBUG_LOCUS( PRIMOLOC );	\
		oc=	0;	\
		if( *Edge( cubeΩ ) !=0 ){	printf( lightning ); printf("\n!	 the nube is Rube\n"); }


/*		ANTELOC		/*	Vector [u] locates the left cusp of cube iC and iC+1			*/
#define	ANTELOC( $t )		/*	Vector [u] locates the left cusp of cube iC and iC+1			*/	\
		MxRESET;			DeICEz_uKE_( $t ); 									oC	=16;	dBUG_LOCUS( ANTELOC );
		/*					^dependent on CS being up to date with SvCUR( cube )		*/

#define	ANTELOC¹( $t )	/*	Vector [u] locates the left cusp of cube iC and iC+1			*/	\
		MxRESET¹;			DeICEz_uKE_( $t ); 									oC	=16;	dBUG_LOCUS( ANTELOC );
		/*					^dependent on CS being up to date with SvCUR( cube )		*/

#define	ReANTELOC																		dBUG_ReLOC( ReANTELOC )	\
		ic	=-1;			cubeΩ =	SvPVbyte(	svΩ	= *( Aº+	iC -1 ),	CSΩ );					\
		zcΩ	=	zcOf(	cubeΩ );									CS = SvCUR( sv );			\
		zc	=	zcOf(	cube );															\
		pq	=			cube +16;														dBUG_ReLOC_CLOSE( ReANTELOC )	\

#define	ReINTERLOC																		dBUG_ReLOC(  ReINTERLOC )	\
		ic	=-1;	cubeΩ =	cube;		svΩ	=	sv;			CSΩ =	CS;						\
		zcΩ	=	zc;		cube =	SvPVbyte(	sv	= *(++	iC +Aº ),	CS	);					\
				zc =zcOf(	cube );															\
		pq	=			cube +16;														dBUG_ReLOC_CLOSE( ReINTERLOC )	\

#define	ReINTERLOC¹																		dBUG_ReLOC( ReINTERLOC1 )	\
		ic	=-1;	cubeΩ =	cube;		svΩ	=	sv;			CSΩ =	CS;						\
		zcΩ	=	zc;		cube =	cube¹;		sv	= *(++	iC +Aº );	CS = SvCUR( sv );			\
				zc =zcOf(	cube );															\
		pq	=			cube +16;														dBUG_ReLOC_CLOSE( ReINTERLOC1 )	\



/*		INTERLOC( $0, $1)		Vectors [u, v] interlocate the cusp of cubes iC-1 and iC			*/
#define	INTERLOC( $0, $1)	/*	Vectors [u, v] interlocate the cusp of cubes iC-1 and iC			*/	\
	v=$1; K[ u = $0 ] =	cube[ 0 ];	DeICE0u(   	$0,	$1	);	E[ $0 ] =	*Edge( cubeΩ )	+A[$0] +B[$0];						\
	izΩ = zc = zcOf(	cube );										CS = SvCUR(	sv );	oC	=	16;					\
	oc= ixº= 0;				bal_iC=0;	\
	I[$0] =ic =0;				RW[ $0  ]= mod;										iCª	=	iC;					dBUG_LOCUS( INTERLOC );	\

/*		INTERLOC_NX			Vectors [0, 1] interlocate the cusp of cubes iC-1 and iC			*/
#define	INTERLOC_NX		/*	Vectors [0, 1] interlocate the cusp of cubes iC-1 and iC			*/	\
	izΩ = zc = zcOf(	cube );								CS = SvCUR(	sv );			oC	=	16;	bal_iC=0;			\
	u=0; v=1;					I[0] =ic =0;				RW[ 0  ]= mod;				iCª	=	iC;					\
	oc= ixº= 0; K[0] = cube[ 0];	DeICE0u(   	0,	1	);	E[ 0 ] =	*Edge( cubeΩ )	+A[0] +B[0];						dBUG_LOCUS( INTERLOC);	\

/*		INTERLOC_1X			Vectors [0, 1] interlocate the cusp of cubes iC and iC+1		*/
#define	INTERLOC_1X		/*	Vectors [0, 1] interlocate the cusp of cubes iC and iC+1		*/	\
	izΩ = zc = zcOf(	cube );								CS = SvCUR(	sv );		/*	oC	=	16;	bal_iC=0;	*/		\
	u=0; v=1;					I[0] =ic =0;				RW[ 0  ]= mod;				iCª	=	iC;					\
/*	oc=	ixº= 0;*/ K[0]= cube[ 0];	DeICE0u(   	0,	1	);	E[ 0 ] =	*Edge( cubeΩ )	+A[0] +B[0];						dBUG_LOCUS( INTERLOC );


/*		INTERLOCea			Vectors [0, 1] interlocate the cusp of cubes iC and iC+1		*/
#define	INTERLOCea( $uº, $vº )/*	Vectors [0, 1] interlocate the cusp of cubes iC and iC+1		*/	\
	izΩ = zc = zcOf(	cube );								CS = SvCUR(	sv );			oC	=	16;	bal_iC=0;			\
	u=$uº; v=$vº;				I[ $uº] =ic =0;				RW[ $uº]= mod;				iCª	=	iC+1;				\
	oc= ixº= 0; K[$uº] = cube[ 0];	DeICE0u(   	$uº,	$vº	);	E[ $uº ] =	*Edge( cubeΩ )	+A[ $uº ] +B[ $uº ];					dBUG_LOCUS( INTERLOC );	\

/*		INTERLOC_NX¹		Vectors [0, 1] interlocate the cusp of cubes iC and iC+1		*/
#define	INTERLOC_NX¹( $uº, $vº )/*	Vectors [0, 1] interlocate the cusp of cubes iC and iC+1		*/	\
	izΩ = zc = zcOf(	cube );								CS = SvCUR(	sv );			oC	=	16;	bal_iC=0;			\
	u=$uº; v=$vº;				I[ $uº] =ic =0;				RW[ $uº]= mod;				iCª	=	iC;					\
	oc= ixº= 0; K[$uº] = cube[ 0];	DeICE0u(   	$uº,	$vº	);	E[ $uº ] =	*Edge( cubeΩ )	+A[ $uº ] +B[ $uº ];					dBUG_LOCUS( INTERLOC );	\




/*		INTRaLOC			Vectors [u, v] intralocate cube iC							*/
#define	INTRaLOC		/*	Vectors [u, v] intralocate cube iC							*/	\
		zcΩ = zcOf(	cube );				svΩ = *( AvARRAY( avICE) +( iC -1 ) );			oC	=	16;					\
					cubeΩ = SvPVbyte(	svΩ, CSΩ );															\
		zcΩ = zcOf(	cubeΩ );								CS = SvCUR(	sv );			iCª	=	iC;					dBUG_LOCUS( INTRaLOC );	\

/*		INTRaLOC1Up		Vectors [u, v] intralocate opscope of x as cycla (ic-1, ic) in cube iC+1						*/
#define	INTRaLOC1Up	/*	Vectors [u, v] intralocate opscope of x as cycla (ic-1, ic) in cube iC+1						*/	\
	if(	zC 	!= iC ){	cubeΩ =	cube;		svΩ			=				sv;			oC	=	16;					\
		zcΩ = zcOf(	cubeΩ );	CSΩ=SvCUR(	svΩ );  cube	=	SvPVbyte(	sv =*( Aº +(	iCª=	++	iC ) ), CS	);			\
	}else{			cubeΩ = (ui08*) SvPVbyte_nolen( *( Aº+iC-1) ); CS=SvCUR(	sv =*( Aº +(	iCª=		zC ) )	); GE	goto	_epiloc;		\
		}																									dBUG_LOCUS( INTRaLOC1Up );

/*		INTRaLOC1Up_EX( $BREAKER, $TO )		Vectors [u, v] intralocate opscope of x as cycla (ic-1, ic) in cube iC+1  (exclusion op ver.)		*/
#define	INTRaLOC1Up_EX( $BREAKER, $TO )	/*	Vectors [u, v] intralocate opscope of x as cycla (ic-1, ic) in cube iC+1  (exclusion op ver.)		*/	\
	if(	zC != iC ){	cubeΩ =	cube;		svΩ			=				sv;			oC	=	16;							\
		zcΩ = zcOf(	cubeΩ );	CSΩ=SvCUR(	svΩ );  cube	=	SvPVbyte(	sv =*( Aº +(	iCª=	++	iC ) ), CS	);					\
	}else{	miss+=1+za-a;								CS = SvCUR(	sv );			iCª=		zC;	GX	$BREAKER $TO;	\
		}																									dBUG_LOCUS( INTRaLOC1Up_EX_GO );

#define $GOTO	goto
#define $RETURN	return

/*		INTRaLOC1Up_EX_GO($TO)	*/
#define	INTRaLOC1Up_EX_GO($TO)		INTRaLOC1Up_EX( $GOTO, $TO)
/*		INTRaLOC1Up_EX_RET($TO)	*/
#define	INTRaLOC1Up_EX_RET($TO)		INTRaLOC1Up_EX( $RETURN, $TO)


/*		CoINTRaLOC_IMPL(		$x, φ )		Vectors [u, v] intralocate opscope of next x as cycla (ic-1, ic) in current cube (iC)		*/
#define	CoINTRaLOC_IMPL(		$x, φ )	/*	Vectors [u, v] intralocate opscope of next x as cycla (ic-1, ic) in current cube (iC)		*/		\
	if(							$x φ E[ u ] ){																	dBUG_CoLOC( CoINTRaLOC )		\
		if( ixª == 0xFFF){		/*	MkIn possible	*/																\
			if(		RW[ v ] >ok ){	MkIn;		ReICEuO(	u, v );										u=v++;	dBUG_ƒSUB( 1 );	\
				if(				$x φ E[ u ] ){	ReICEuOx(	u, v ); 					$deIce_vKEI( $ea);		u=v++;	\
					while(		$x φ E[ u ] ){	Oª[ v ] =Oª[ u ] +L[ u ];					DeICE_vKEI( u, v );		u=v++; }	\
						}\
			}else if(	RW[ u ] >ok ){	MkIn;		ReICEuO(	u, v );	if( RW[ v ] == null )	$deIce_vKEI( $ea);		u=v++;	dBUG_ƒSUB( 2 );	\
					while(		$x φ E[ u ] ){	Oª[v]=Oª[u] +L[u];						DeICE_vKEI( u, v );		u=v++; }	\
							/*	MkIn cancelled */\
			}else	{					/*	Oª[ v ] =Oª[ u ] +L[ u ];*/	if( RW[ v ] == null )	$deIce_vKEI( $ea);		u=v++;	dBUG_ƒSUB( 3 );	\
					while(		$x φ E[ u ] ){/* Oª[ v ] =Oª[ u ] +L[ u ];*/					DeICE_vKEI( u, v );		u=v++; }	\
					}																						\
		}else if(		RW[ v ] >ok ){				ReICEuOx(	u, v );										u=v++;	dBUG_ƒSUB( 11 );	\
			if(					$x φ E[ u ] ){	ReICEuOx(	u, v );					$deIce_vKEI( $ea);		u=v++;	\
					while(		$x φ E[ u ] ){	Oª[ v ] =Oª[ u ] +L[ u ];					DeICE_vKEI( u, v );		u=v++; }	\
					}\
		}else if(		RW[ u ] >ok ){				ReICEuOx(	u, v );	if( RW[ v ] == null )	$deIce_vKEI( $ea);		u=v++;	dBUG_ƒSUB( 12 );	\
					while(		$x φ E[ u ] ){	Oª[ v ] =Oª[ u ] +L[ u ];					DeICE_vKEI( u, v );		u=v++; }	\
		\
		}else		{						Oª[ v ] =Oª[ u ] +L[ u ];	if( RW[ v ] == null )	$deIce_vKEI( $ea);		u=v++;	dBUG_ƒSUB( 13 );	\
					while(		$x φ E[ u ] ){	Oª[ v ] =Oª[ u ] +L[ u ];					DeICE_vKEI( u, v );		u=v++; }	\
		}			}																						dBUG_CoLOC_CLOSE( CoINTRaLOC )

#define											φ_gt  	>
#define	CoINTRaLOC(    	$x )	CoINTRaLOC_IMPL( $x,	φ_gt  	)
#define											φ_gteq	>=
#define	CoINTRaLOC_gteq(	$x )	CoINTRaLOC_IMPL( $x,	φ_gteq	)


/*		CoANTELOC(  )		 	Vectors [u, v] interlocate opscope of next x, bridging cubes ( iC, iC+1 ).				*/
#define	CoANTELOC(  )		 /*	Vectors [u, v] interlocate opscope of next x, bridging cubes ( iC, iC+1 ).				*/	dBUG_CoLOC( CoANTELOC ); \
	if(							ic< zc	){																	\
		if( ixª != 0xFFF ){			/*	MkIn already on.	*/														\
			if(		RW[ v ] >ok )	{			ReICEuOx(	u, v );										u=v++;	\
				if(				ic< zc	){	ReICEuOx(	u, v );					$deIce_vKEI( $ea);		u=v++;	\
					while(		ic< zc	){	Oª[ v ] =Oª[ u ] +L[ u ];					DeICE_vKEI(	u, v	);	u=v++; }	\
					}																						dBUG_ƒSUB(1);	\
			}else if(	RW[ u ] >ok )	{			ReICEuOx(	u, v );	if( RW[ v ] == null )	$deIce_vKEI( $ea);		u=v++;	\
				while(			ic< zc	){	Oª[ v ] =Oª[ u ] +L[ u ];					DeICE_vKEI(	u, v	);	u=v++; }	\
																											dBUG_ƒSUB(2);	\
			}else/*	no mods	*/	{			Oª[ v ] =Oª[ u ] +L[ u ];	if( RW[ v ] == null )	$deIce_vKEI( $ea);		u=v++;	\
				while(			ic< zc	){	Oª[ v ] =Oª[ u ] +L[ u ];					DeICE_vKEI(	u, v	);	u=v++; }	\
								}																			dBUG_ƒSUB(3);	\
	/*	MkIn:	only if mods were made	*/		\
		}else{	\
			if(		RW[ v ] >ok )	{	MkIn;	ReICEuO(	u, v );										u=v++;	\
				if(				ic< zc	){	ReICEuOx(	u, v );					$deIce_vKEI( $ea);		u=v++;	\
					while(		ic< zc	){	Oª[ v ] =Oª[ u ] +L[ u ];					DeICE_vKEI(	u, v	);	u=v++; }	\
					}																						dBUG_ƒSUB(11);	\
			}else if(	RW[ u ] >ok )	{	MkIn;  	ReICEuO(	u, v );	if( RW[ v ] == null )	$deIce_vKEI( $ea);		u=v++;	\
				while(			ic< zc	){	Oª[ v ] =Oª[ u ] +L[ u ];					DeICE_vKEI(	u, v	);	u=v++; }	dBUG_ƒSUB(12);	\
			}else/*	no mods	*/	{								if( RW[ v ] == null )	$deIce_vKEI( $ea);		u=v++;	\
				while(			ic< zc	){										DeICE_vKEI(	u, v	);	u=v++; }	\
	/*	2026-10-02:	A whole branch was deleted here, refer to backups.  Partially restored in "CoANTELOC2"	*/				dBUG_ƒSUB(13);	\
			}						}		\
	}else						{			/*	case 23: absolutely nothing to do		*/							dBUG_ƒSUB(23);	\
								}			O [ v ] = O [ u ] +L[ u ];		/*	I[ v ] = I[ u ] +1;	*/					dBUG_CoLOC_CLOSE( CoANTELOC );



/*		CoANTELOC2(  )		 	Vectors [u, v] interlocate opscope of next x, bridging cubes ( iC, iC+1 ).				*/
#define	CoANTELOC2(  )		 /*	Vectors [u, v] interlocate opscope of next x, bridging cubes ( iC, iC+1 ).				*/	dBUG_CoLOC( CoANTELOC2 );	\
	if(							ic< zc	){																	\
		if( ixª != 0xFFF ){			/*	MkIn already on.	*/														\
			if(		RW[ v ] >ok )	{			ReICEuOx(	u, v );										u=v++;	\
				if(				ic< zc	){	ReICEuOx(	u, v );					$deIce_vKEI( $ea);		u=v++;	\
					while(		ic< zc	){	Oª[ v ] =Oª[ u ] +L[ u ];					DeICE_vKEI(	u, v	);	u=v++; }	\
					}																						dBUG_ƒSUB(1);	\
			}else if(	RW[ u ] >ok )	{			ReICEuOx(	u, v );	if( RW[ v ] == null )	$deIce_vKEI( $ea);		u=v++;	\
				while(			ic< zc	){	Oª[ v ] =Oª[ u ] +L[ u ];					DeICE_vKEI(	u, v	);	u=v++; }	\
																											dBUG_ƒSUB(2);	\
			}else/*	no mods	*/	{			Oª[ v ] =Oª[ u ] +L[ u ];	if( RW[ v ] == null )	$deIce_vKEI( $ea);		u=v++;	\
				while(			ic< zc	){	Oª[ v ] =Oª[ u ] +L[ u ];					DeICE_vKEI(	u, v	);	u=v++; }	\
								}																			dBUG_ƒSUB(3);	\
	/*	MkIn:	only if mods were made	*/		\
		}else{	\
			if(		RW[ v ] >ok )	{	MkIn;	ReICEuO(	u, v );										u=v++;	\
				if(				ic< zc	){	ReICEuOx(	u, v );					$deIce_vKEI( $ea);		u=v++;	\
					while(		ic< zc	){	Oª[ v ] =Oª[ u ] +L[ u ];					DeICE_vKEI(	u, v	);	u=v++; }	\
					}																						dBUG_ƒSUB(11);	\
			}else if(	RW[ u ] >ok )	{	MkIn;  	ReICEuO(	u, v );	if( RW[ v ] == null )	$deIce_vKEI( $ea);		u=v++;	\
				while(			ic< zc	){	Oª[ v ] =Oª[ u ] +L[ u ];					DeICE_vKEI(	u, v	);	u=v++; }	dBUG_ƒSUB(12);	\
			}else/*	no mods	*/	{								if( RW[ v ] == null )	$deIce_vKEI( $ea);		u=v++;	\
				while(			ic< zc	){										DeICE_vKEI(	u, v	);	u=v++; }	dBUG_ƒSUB(13);	\
			}					}			Oª[ v ] =Oª[ u ] +L[ u ];												\
	}else if(				u< izΩ )	{			\
		if( ixª == 0xFFF ){				MkIn;	ReICEuO(	u, v );	u=v++;	\
				while(	u< izΩ )		{		ReICEuOx(	u, v );	u=v++;	\
									}																		dBUG_ƒSUB(21);	\
		}else{ do	{							ReICEuOx(	u, v );	u=v++;	\
				} while(	u< izΩ );																				dBUG_ƒSUB(22);	\
			}								Oª[ v ] =Oª[ u ] +L[ u ];			\
	}else					{				/*	case 23: absolutely nothing to do		*/							dBUG_ƒSUB(23);	\
							}																				dBUG_CoLOC_CLOSE( CoANTELOC2 );

#define EPILOC( $u, $v )	iCª= iC;	/*	E []			A []			B []		O/I []	*/							\
									E[$v] =x+1;	A[$v]=x-E[$u];	B[$v]=1;	I[$v]=zc;




/*		CoEPILOC				Vectors [u, v] epilocate opscope of next x, crossing the End Of Object vmap boundary.	*/
#define	CoEPILOC_IMPL( $END ) /*	Vectors [u, v] epilocate opscope of next x, crossing the End Of Object vmap boundary.	*/	dBUG_LOCUS( CoEPILOC );	\
	if(							ic< zc	){	/*	re-encode the mod range up to end-of-cube (ic==zc).				*/	\
	/*	MkIn:	already on, continue run.	*/	\
		if( ixª != 0xFFF ){																						\
			if(		RW[ v ] >ok )	{			ReICEuOx(	u, v );										u=v++;	dBUG_ƒSUB(10);	\
				if(				ic< zc	){	ReICEuOx(	u, v );					$deIce_vKEI( $ea);		u=v++;	dBUG_ƒSUB(11);	\
					while(		ic< zc	){	Oª[ v ] =Oª[ u ] +L[ u ];					DeICE_vKEI(	u, v	);	u=v++; }	dBUG_ƒSUB(12);	\
					}						\
			}else if(	RW[ u ] >ok )	{			ReICEuOx(	u, v );	if( RW[ v ] == null )	$deIce_vKEI( $ea);		u=v++;	dBUG_ƒSUB(20);	\
				while(			ic< zc	){	Oª[ v ] =Oª[ u ] +L[ u ];					DeICE_vKEI(	u, v	);	u=v++; }	\
											\
			}else				{			Oª[ v ] =Oª[ u ] +L[ u ];	if( RW[ v ] == null )	$deIce_vKEI( $ea);		u=v++;	dBUG_ƒSUB(30);	\
				while(			ic< zc	){	Oª[ v ] =Oª[ u ] +L[ u ];					DeICE_vKEI(	u, v	);	u=v++; }	\
								}																			\
	/*	MkIn:	before mods; at end if none	*/	\
		}else{	\
			if(		RW[ v ] >ok )	{	MkIn;	ReICEuO(	u, v );										u=v++;	dBUG_ƒSUB(40);	\
				if(				ic< zc	){	ReICEuOx(	u, v );					$deIce_vKEI( $ea);		u=v++;	\
					while(		ic< zc	){	Oª[ v ] =Oª[ u ] +L[ u ];					DeICE_vKEI(	u, v	);	u=v++; }	\
					}						Oª[ v ] =Oª[ u ] +L[ u ];												\
			\
			}else if(	RW[ u ] >ok )	{	MkIn;  	ReICEuO(	u, v );	if( RW[ v ] == null )	$deIce_vKEI( $ea);		u=v++;	dBUG_ƒSUB(50);	\
				while(			ic< zc	){	Oª[ v ] =Oª[ u ] +L[ u ];					DeICE_vKEI(	u, v	);	u=v++; }	\
											Oª[ v ] =Oª[ u ] +L[ u ];												\
			\
			}else /*	no mods	*/	{								if( RW[ v ] == null )	$deIce_vKEI( $ea);		u=v++;	\
				while(			ic< zc	){										DeICE_vKEI(	u, v	);	u=v++; }	\
									MkIn;	Oª[ u ] =O [ u ];													\
											Oª[ v ] =O [ u ] +L[ u ];												dBUG_ƒSUB(60);	\
			}					}																			\
		if(				u< izΩ )	{			/*	if the mod range extends the cube, keep encoding 'til u==izΩ.		*/	dBUG_ƒSUB(70);	\
			do	{							ReICEuOx(	u, v );	u=v++;														\
				} while(	u< izΩ	);																			dBUG_ƒSUB(71);	\
								}			Oª[ v ] =Oª[ u ] +L[ u ];												\
	}else if(				u< izΩ	){			/*	end-of-cube already; Mkin and encode extended mod range.		*/	\
	/*	MkIn:	already on, continue run.	*/	\
		if( ixª != 0xFFF){ do	{					ReICEuOx(	u, v );	u=v++;										\
						} while(	u< izΩ	);																	dBUG_ƒSUB(13);	\
	/*	MkIn:	before mods if any exist	*/	\
		}else{ while( mod >RW[ u ] )	{								u=v++;	if( u == izΩ ){	dBUG_ƒSUB(7); G$($END); goto	$END; }			\
								}	MkIn;	ReICEuO(	u, v );	u=v++;										\
			while(				u< izΩ	){	ReICEuOx(	u, v );	u=v++;	}									dBUG_ƒSUB(8);	\
			}					\
	/*	MkIn:	on izΩ, finally, if all else fails	*/	\
	}else if( ixª == 0xFFF ) 			{	MkIn;	Oª[ u ] =O [ u ];													dBUG_ƒSUB(15);	\
											Oª[ v ] =O [ u ] +L[ u ];												\
	}else						{			Oª[ v ] =Oª[ u ] +L[ u ];												dBUG_ƒSUB(16);	\
								}			\
	$END:									O [ v ] =O [ u ] +L[ u ];				I[ v ] = I[ u ] +1;					dBUG_LOCUS_CLOSE( CoEPILOC );

#define	CoEPILOC()	CoEPILOC_IMPL( SYM( CoEPI_END, __LINE__ ) )



/*		ReINTRaLOC			Vectors [u, v] intralocate opscope of next x as cycla (ic-1, ic) in following cube (++iC)			*/
#define	ReINTRaLOC		/*	Vectors [u, v] intralocate opscope of next x as cycla (ic-1, ic) in following cube (++iC)			*/	//dBUG_LOCUS( ReINTRaLOC (not implemented) );
		//not implemented



#define EPIGEN( $u, $v,		$izΩ_MAX, $RV )	char xc=oc+zc;													dBUG_LOCUS( EPIGEN );	\
	if( ixª==0xFFF)  				w = $v;							RW[ $u ]=new;								\
	do	{ /*		E[]				I []		A []		O []		B []		RW []		*/							\
		if(		E[ $u ]<	x )	{ 	I[$v]=xc;							RW[ $v ]=new;								\
		++	izΩ;	E[ $v ] =	x+1;				A[ $v ]=x-E[ $u ];	B[ $v ]=1;			ReICEuOx( $u, $v ); $u=$v++;	\
			$izΩ_MAX( 255, $RV );																			\
		}else if(	E[ $u ]==	x )	{						  ++	B[ $u];											\
			++	E[ $u ];		}																			\
		if( za!=a )			x =ARG( ++a ); else	break; 															\
		} while( 1 );								O[ $v	]=oC+CS-16;			ReICEuOx( $u, $v );			\
	MkOutZ(0);									Oª[ $v+1	]=Oª[ $v ]+L[ $v ];		\
/*	cS=sprintf( aString, "\nEPIGEN: O[ v: %d]: %d )=(oC: %d)+(CS:%d)-16;\n\n", $v, O[$v], oC, CS );	AvDBUG_PUSH(aString, cS);	*/	\
	if( bal_iC && iCª!=iC ) _sv_commit_nx();  else _sv_commit_1x();		ixª=0xFFF;										dBUG_LOCUS_CLOSE( EPIGEN );
			/*					Op#		E []				A []			B []				RW []	O/I []		L []	*/
#define EPI_EA( $RV)																		char		xc=oc+zc;	\
		if(		x > E[ u ] ){					E[ v ] = x+1;		A[ v ]=x-E[ u ];	B[ v ]=1;			vNEW;	I[ v ]=xc;	\
					++	izΩ;		OpEv				ReICEuOx(	u, v ); 	u=v++;		\
						izΩ_HARD_RESET_EA_EPI( 255, $RV);					\
		}else if(	x ==E[ u ] ){		OpEu	++	E[ u ];					  ++	B[ u ];		}

#define EPI_EA¹( $RV)																		char		xc=oc+zc;	\
		if(		x > E[ u ] ){					E[ v ] = x+1;		A[ v ]=x-E[ u ];	B[ v ]=1;			vNEW;	I[ v ]=xc;	\
					++	izΩ;		OpEv				ReICEuOx(	u, v ); 	u=v++;		\
						izΩ_HARD_RESET_EA¹_EPI( 255, $RV);					\
		}else if(	x ==E[ u ] ){		OpEu	++	E[ u ];					  ++	B[ u ];		}

#define NOTHING_1A( $1 )
#define NOTHING_2A( $1, $2 )

#define EPIGEN_1X( $u, $v, $RV )	EPIGEN( $u, $v, NOTHING_2A,		$RV	)
#define EPIGEN_NX( $u, $v, $RV )	EPIGEN( $u, $v, izΩ_HARD_RESET_EPI,	$RV		)




#define EPILOG( $E0, $u, $v )			AvICExt( x, pq, pk, buf, E_, avArg, a, za );

/*	"AvICExt" is a better and worse algorithm than "EPIGEN".	

	AvICExt is simpler; it just iterates and spits out cubes of length 7 with no control over the length of the final cube;
	however, it skips a lot of processing, and without doing in-depth benchmarking, the most obvious conclusion
	is that AvICExt is better with processor resources, and EPIGEN is better with memory.

	The functional difference with EPIGEN is that it utilizes the balanced fragmentation logic of SvCOMMIT, which
	splits the difference of the remaining cycla between the first and the last in the series, guaranteeing that
	the number of new cubes generated will provide optimal capacity to utilize their combined allocations efficiently.

	I honestly cannot rule out using them both in the same methods for different cases.

	Another functional advantage which EPIGEN has is that it integrates seamlessly with operational method logic,
	continuing the modification range where _set() family of accessors overruns the logical end of the object,
	and this point might be the deciding factor.

	I would love to see beautifully concise and and elegantly streamlined code, but I don't know if that's the top priority here.
	*/

	


/*		SvCOMMIT		Mark-out the modification range and call _sv_commit...() to re-balance the SV[s]				*/
#define	SvCOMMIT	/*	Mark-out the modification range and call _sv_commit...() to re-balance the SV[s]				*/	dBUG_LOCUS( SvCOMMIT );	\
	if( ixª == 0xFFF ){	/* envelope not marked in yet 	*/											\
		if(		RW[ v ] >ok	)	{	MkIn;			ReICEuO( u, v );	u=v++; ReICEuOx( u, v );	MkOut(1);	if( bal_iC && iCª< iC ) _sv_commit_nx();  else _sv_commit_1x();	ixª=0xFFF;	\
		}else if(	RW[ u ] >ok	)	{	MkIn;			ReICEuO( u, v );							MkOut(2);	if( bal_iC && iCª< iC ) _sv_commit_nx();  else _sv_commit_1x();	ixª=0xFFF;	\
		}else if(	RW[ u ]!=del	)	{	/* no mods */		cubeΩ= cube; CSΩ=CS; svΩ=sv; zcΩ= zc;		/* nothing to commit */		 									/*	ixª=0xFFF; */	\
		}else /*	ablative		*/	{	MkIn;			Oª[ v ] =Oª[ u ] =O[ u ];						MkOut_(3);	if( bal_iC && iCª< iC ) _sv_commit_nx();  else _sv_commit_1x();	ixª=0xFFF;	\
				RW[ izΩ+1 ]=null;	}															\
	}else if(		RW[ v ] >ok	)	{					ReICEuOx( u, v );	u=v++; ReICEuOx( u, v );	MkOut(4);	if( bal_iC && iCª< iC ) _sv_commit_nx();  else _sv_commit_1x();	ixª=0xFFF;	\
	}else if(		RW[ u ] >ok	)	{					ReICEuOx( u, v );							MkOut(5);	if( bal_iC && iCª< iC ) _sv_commit_nx();  else _sv_commit_1x();	ixª=0xFFF;	\
	}else if(		RW[ u ]==ok	)	{					Oª[ v ] =Oª[ u ]+L[ u ];						MkOut(6);	if( bal_iC && iCª< iC ) _sv_commit_nx();  else _sv_commit_1x();	ixª=0xFFF;	\
	}else if(		RW[ u ]==null	)	{					Oª[ v ] =Oª[ u ];							MkOut(8);	if( bal_iC && iCª< iC ) _sv_commit_nx();  else _sv_commit_1x();	ixª=0xFFF;	\
	}else 	/*	ablative		*/	{					Oª[ v ] =Oª[ u ];							MkOut_(9);	if( bal_iC && iCª< iC ) _sv_commit_nx();  else _sv_commit_1x();	ixª=0xFFF;	\
				RW[ izΩ+1 ]=null;	}					\



/*		SvCOMMIT¹($ea)		Mark-out the modification range and call _sv_commit...() to re-balance the SV[s]				*/
#define	SvCOMMIT¹($ea)	/*	Mark-out the modification range and call _sv_commit...() to re-balance the SV[s]				*/	dBUG_LOCUS( SvCOMMIT );	\
	if( ixª == 0xFFF ){	/* envelope not marked in yet 	*/											\
		if(		RW[ v ] >ok	)	{	MkIn;			ReICEuO( u, v );	u=v++; ReICEuOx( u, v );	MkOut(1);	if( bal_iC && iCª< iC ) _sv_commit_nx_ea( $ea);  else _sv_commit_1x_ea( $ea);	ixª=0xFFF;	\
		}else if(	RW[ u ] >ok	)	{	MkIn;			ReICEuO( u, v );							MkOut(2);	if( bal_iC && iCª< iC ) _sv_commit_nx_ea( $ea);  else _sv_commit_1x_ea( $ea);	ixª=0xFFF;	\
		}else if(	RW[ u ]!=del	)	{	/* no mods */		cubeΩ= cube; CSΩ=CS; svΩ=sv; zcΩ= zc;		/* nothing to commit */		 									/*	ixª=0xFFF; */	\
		}else /*	ablative		*/	{	MkIn;			Oª[ v ] =Oª[ u ] =O[ u ];						MkOut_(3);	if( bal_iC && iCª< iC ) _sv_commit_nx_ea( $ea);  else _sv_commit_1x_ea( $ea);	ixª=0xFFF;	\
				RW[ izΩ+1 ]=null;	}															\
	}else if(		RW[ v ] >ok	)	{					ReICEuOx( u, v );	u=v++; ReICEuOx( u, v );	MkOut(4);	if( bal_iC && iCª< iC ) _sv_commit_nx_ea( $ea);  else _sv_commit_1x_ea( $ea);	ixª=0xFFF;	\
	}else if(		RW[ u ] >ok	)	{					ReICEuOx( u, v );							MkOut(5);	if( bal_iC && iCª< iC ) _sv_commit_nx_ea( $ea);  else _sv_commit_1x_ea( $ea);	ixª=0xFFF;	\
	}else if(		RW[ u ]==ok	)	{					Oª[ v ] =Oª[ u ]+L[ u ];						MkOut(6);	if( bal_iC && iCª< iC ) _sv_commit_nx_ea( $ea);  else _sv_commit_1x_ea( $ea);	ixª=0xFFF;	\
	}else if(		RW[ u ]==null	)	{					Oª[ v ] =Oª[ u ];							MkOut(8);	if( bal_iC && iCª< iC ) _sv_commit_nx_ea( $ea);  else _sv_commit_1x_ea( $ea);	ixª=0xFFF;	\
	}else 	/*	ablative		*/	{					Oª[ v ] =Oª[ u ];							MkOut_(9);	if( bal_iC && iCª< iC ) _sv_commit_nx_ea( $ea);  else _sv_commit_1x_ea( $ea);	ixª=0xFFF;	\
				RW[ izΩ+1 ]=null;	}					\


