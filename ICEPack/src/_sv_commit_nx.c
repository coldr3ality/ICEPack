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

#if !defined( _sv_commit_nx_EaCX_VER )
	#include "EXTERN.h"
	#include "perl.h"
	#include "XSUB.h"
	#include "dBUG.h"

	#include	"_sv_commit.h"
	#include	"_sv_commit_nx.h"
	#include	"_AvSEQ.h"
	#include	"SwCASE.h"
	enum	opStat	{null,	del,		ok,		mod,	new		};
	#include	"access_extern.h"
void		_sv_commit_nx(				){
	SV				*sv0,		*sv¹,		*svⁿ,		*sv²,					/*	svΩ 	[global]	*/ *	svª	= *( AvARRAY( avICE) +iCª );
	SSize_t			CSº,   		CS¹,  		CSⁿ, 		CS²,		xC,  	endo_C,/*	CSΩ	[global]	*/	CSª	= SvCUR( svª );
#else
void 	_sv_commit_nx_ea( struct EaCx¹ *ea	){
	#include "EaCx_def_alias.h"
//	printf("\n%s: ix\xA7, iz\xEA: %X, %X\n", __FUNCTION__, ixº, izΩ );
	SV				*sv0,		*sv¹,		*svⁿ,		*sv²;					/*	svΩ 	[global]	*/	svª	= *( AvARRAY( avICE) +iCª );
	SSize_t			CSº,   		CS¹,  		CSⁿ, 		CS²,		xC,  	endo_C;/*	CSΩ	[global]	*/	CSª	= SvCUR( svª );
#endif

	ui64			head, body, tail, hipa, iCx;
	short			ix,		iz,		/*	temp iterators for ReFLOW_AC, ReFLOW_DC, ICEPACK, iCEPACK, ICEpACK and iCEpACK	*/
				/*	ixº	*/	izº,		/*	last index					of first cube (cubeº_		*/
					ix¹,	  	iz¹,		/*	start/end vector map indeces	of second		post-commit output cube		*/
					ixⁿ, _ixⁿ,	izⁿ,		/*	start/end vector map indeces	of endogenous	post-commit output cube[s]		*/
					ix²,		iz²,		/*	start/end vector map indeces	next-to-last		post-commit output cube		*/
					ixΩ;	/*	izΩ;	*/	/*	start/end vector map indeces	of last (global)		post-commit output cube		*/
	unsigned char		i, o,		/* cube dbug scratch indeces		*/
			*p_, /*	*cube	=NULL,	*/							/*	last				pre-commit source cube (global)	*/
			*pº, 	*cubeº,										/*	first				post-commit output cube 		*/
			*p¹, 	*cube¹	=NULL,								/*	second			post-commit output cube		*/
			*pⁿ, 	*cubeⁿ	=NULL,								/*	endo			post-commit output cube		*/
			*p², 	*cube²	=NULL,								/*	next-to-last		post-commit output cube		*/
			*pΩ,/*	*cubeΩ	=NULL,*/								/*	last	(global)		secondary active cube			*/
					bs,
					lpXen, enXhp,
					exo_c,														/*	cycla count				balances		the terminating fragment	in	char *	SvPVbyte( *( AvARRAY( avICE ) +iCO), CS )	*/
					endo_c;														/*	cycla count				balances		the endogenous fragment[s]	in	char *	SvPVbyte( *( AvARRAY( avICE ) +iCX), CS )	*/
	short	pre_q,													preΩ_q,		/*	q-data length sum			specs		the pre-op  mod. cycla		in	char *	cube				*/
			post_q,	postº_q,		post¹_q,		postⁿ_q,		post²_q,		postΩ_q;		/*	q-data length sum			measures	the post-op mod. cycla		in	char *	cube				*/
	unsigned char					lp¹_q,		lpⁿ_q,		lp²_q,		lpΩ_q,		/*	q-data length				defines		the "low pass" range	 	in	char *	cube				*/
			hp_q,	hpº_q,		hp¹_q,					hp²_q,		hpΩ_q,		/*	q-data length				defines		the "high pass" range	 	in	char *	cube				*/
					hpº_o,		hp¹_o,					hp²_o,		hpΩ_o;
	char /*	hp_i,				hp¹_i,		hpⁿ_i,		hp²_i,		hpΩ_i,	*/
					zcº,			zc¹,			zcⁿ,	ncⁿ,		zc²,						
			post_xc,	postº_xc, 	post¹_xc, /*	postⁿ_xc, */	post²_xc, 	postΩ_xc,	/*	cycla count	(zero-based )	defines		the post-op mod. range		in	char *	cube				*/
		/*	post_c,*/	postº_c,		post¹_c,	/*	postⁿ_c,	*/	post²_c,		postΩ_c,		/*	cycla count				defines		the post-op mod. range		in	char *	cube				*/
		/*	pre_c,*/	preº_c,		pre¹_c,	/*	preⁿ_c,	*/	pre²_c,		preΩ_c,		/*	cycla count				measures	the pre-op mod. range		in	char *	cube				*/
		/*	pre_xc,*/	preº_xc,		pre¹_xc,	/*	preⁿ_xc,	*/	pre²_xc,		preΩ_xc,		/*	cycla count	(zero-based )	measures	the pre-op mod. range		in	char *	cube				*/
								lp¹_c,	/*	lpⁿ_c,	*/	lp²_c,		lpΩ_c,		/*	cycla count				defines		the "low pass" range		in	char *	cube				*/
		/*	hp_c,	*/			hp¹_c,	/*	hpⁿ_c,	*/	hp²_c,		hpΩ_c,		/*	cycla count				defines		the "high pass" range		in	char *	cube				*/
		/*	rel_c, 	relº_c,	*/	rel¹_c,	/*	relⁿ_c,	*/	rel²_c,		relΩ_c;		/*	cycla count difference		compares	pre & post op cyclum counts	in	matrix { A[], B[], E[], L[] }	*/
	short
		/*	rel_q,	relº_q,		rel¹_q,		relⁿ_q,		rel²_q,	*/	relΩ_q,		/*	q-data length difference		compares	pre & post op q-data totals	in	matrix { A[], B[], E[], L[] }	*/
			tcª =izΩ -ixº, ncª;

#if defined( DEBUG_SvCOMMIT_L0 ) || defined( DEBUG_SvCOMMIT_L1 ) || defined( DEBUG_SvCOMMIT_L1X )
	subcase=0;
	av_push( avDBUG, &PL_sv_undef );	avdbuginx_dmarkcase=AvFILLp( avDBUG );	//reserve a point in the debug output for dBUGNX3 messages
#endif
	char icª	= I[ ixª ];

/*	char icO	= I[ izª ];		I once assumed icO was supposed to be equal to I[ izª ], but it is sometimes +1.
						This happens when ablative ops send a null op range; that is, "replace the op range with nothing".
						Given the mystery is solved, I might want to try this again, since local icO has greater optimization potential.
						The following should work:
	char icO	= I[ ixH-1 ];
						...but again, I might want to revisit the basis of ixH first, since I am so often terming (ixH-1).
*/
//	dBUG_5A( "\r%s: tc\xA6=%d	iC\xA6: %d SvREFCNT( svª ): %d	SvPOK( svª ): %d\n", __FUNCTION__, tcª, iCª, SvREFCNT( svª ), SvPOK( svª ) );

	if(		/*****	ƒsub NX0	*****/	tcª< 0	)		{ /* Multiple cubes annihilated.	*/	iCx=iCª;    	dBUGrackCALL(	0 );
																									dBUG_NX0;
	/*	mark element iC for deletion		*/																
	/*	pad the start of cube (iC+1) by the logical namespace freed by cube run iCª..iC	*/
	//	printAvDBUG();
	//	extern AV* avICE_;
	//	SV* iceB4	= newRV_inc( (SV*) avICE_ );
	//	SV* dump	= toHex( iceB4 );
	//	print_rvAv( dump );
	//	_print_mx( izΩ+8, inª, ixH );


		if( iC == zC ){																			printf("\n\x9Fsub NX0-Z iC#%lld		in %s line %d \n", iC, __FILE__, __LINE__ );
			oC =CS = CSΩ =16;											++iC;
			zcΩ = -1;							svΩ=NULL;	cubeΩ =	nube;
		}else{																				printf("\n\x9Fsub NX0 iC#%lld		in %s line %d \n", iC, __FILE__, __LINE__ );


			oC += CS -16;									cubeº = SvPVbyte_nolen( svª );
			ui64			Ac	= 	*Edge(	cube ) - *Edge(	cubeº );
														svΩ = *(Aº+ ++iC );
										cube = SvPVbyte(	svΩ,	CS );
			oc	+=	zc +1;	zc = zcOf(	cube );
			izΩ	+=	zc +1;
			u = ixª	= izª			= ixº;
			v = inª	= ixH = icO	= ixº+1;		
													pq=cube+16;					O[ u ] =16;	I[ u ]=0;
			switch( cube[ 0 ] ){ SwCASE_IC2ABQ_init16p(	pq,	A[ u ], B[ u ], L[ u ], 	cube, pq,	O[ u ]	); }
														A[ u ] += Ac;
			ReICEuO( u, v );
			post_xc	=	0;																	goto	_NX1;

			}
//  #include "EaCx_undef_alias.h"
		}/*






*/
	else if(	/*****	ƒsub NX1	*****/	tcª< 8	)		{ /* N cubes in, one cube out.	*/	iCx=iCª;		dBUGrackCALL(	1 );		
	//	if( izΩ -ixº <1 || trace ){ trace=1;	printf( "\r	NX1 enter	%s line %d\n",  __FILE__, __LINE__ ); }
		cubeº = SvPVbyte_nolen( svª );																	dBUGmx( izΩ+4, inª, ixH );
		svΩ			=		sv;																		
		post_xc		=		izª		-		ixª;			/* post mod range covers the full run			*/	_NX1:
		xC			=	CS+oC-16;
		relΩ_c		=		tcª		-		zc;		//	alt:	relΩ_c		=		izª	-ixº	-		icO;
		relΩ_q		=	Oª[	inª	]	-	O[	ixH	];		/* rel. dif. in pre-to-post q for full cube run		*/
		CSΩ		=		xC		+		relΩ_q;		/* cubeΩ consolidates "N" cubes				*/
		relΩ_q		=		CSΩ	-		CS;			/* rel. dif. in pre-to-post q for cube Ω			*/
		post_q		=	Oª[	inª	]	-	Oª[	ixª	];		/* length of mod q-data post-op.				*/
		hp_q		= 		xC		-	O[	ixH	];		/* high passthrough q-bytes					*/
		lpΩ_q		=	O[	ixª	]-16;					/* low passthrough q-bytes					*/	dBUG_NX1

		/*	[iC+0]:	IN-SITU HIGHPASS REFLOW			(ƒsub NX1)									*/
		if(			relΩ_q >0 ){	/*	expand	*/					SvCUR_set(	svΩ, 	O[ ixª ]  	);	/* prevent copying obsolete data	*/
														cubeΩ =	SvGROW(	svΩ, 	CSΩ+1);			
				if(	hp_q	)	{	ReFLOW_DX(	cube,	cubeΩ,	relΩ_q, hp_q,	CSΩ,	CS,				__LINE__ );	}
		}else if(		relΩ_q< 0 ){	/*	compact	*/			cubeΩ =	cube;				hpΩ_o =16 +O[ ixH ] -oC;
				if(	hp_q	)	{	ReFLOW_AC(	cube,	cubeΩ,	relΩ_q, hp_q,	Oª[ ixH],	hpΩ_o,			__LINE__ );	}
		}else						/*	shunt	*/		cubeΩ =	cube;								dBUGsvCUR( svΩ, CSΩ );
		cubeΩ[ CSΩ ]=0;						pΩ = 16+		cubeΩ;	SvCUR_set(	svΩ, 	CSΩ );

		/*	[iC+0]:	CROSSLOAD LOWPASS TO CUBEΩ	(ƒsub NX1)									*/
		if(		lpΩ_q	)	{		XLOAD( 	pΩ,	16,			lpΩ_q,	cubeº,	cubeΩ );				
							}	/*	^ crossload lowpass from cubeº (first) to cubeΩ (last)					*/

		/*	[iC+0]:	SPLICE KEYBYTE SECTION			(ƒsub NX1)									*/
		/*	double-crossover re-encoded keybytes with low passthrough from cubeº and high passthrough in-situ	*/
		if(	post_xc >=0 ){	lpXen	=	icª|( post_xc<< 3 );
		/*	post_xc is always >=0 for non-ablative ICEPack setters; e.g: this can occur for unset(), but not set().		*/
			if(		relΩ_c ){
				if(	relΩ_c< 0){		bs = ( -relΩ_c ) << 3;	hipa = *( (ui64*) cube ) >>bs;	}
				else{				bs =   relΩ_c	<< 3;	hipa = *( (ui64*) cube )<< bs;	}
				switch(	lpXen	){	SwCASE_XXOVER_01W(	hipa, 					*( (ui64*) (K +ixº) ),		*( (ui64*) cubeº ),	*( (ui64*) cubeΩ )	) 	}
			}else{				/*	^dbl-xover dbl-wye		^high passthrough, shifted	^endo inclusion src		^low passthrough	^dbl-wye output	*/
				switch(	lpXen	){	SwCASE_XXOVER_01W(	*( (ui64*) cube ),			*( (ui64*) (K +ixº) ),		*( (ui64*) cubeº ),	*( (ui64*) cubeΩ )	) 	}
				}				/*	^dbl-xover dbl-wye		^high passthrough			^endo inclusion src		^low passthrough	^dbl-wye output	*/
									if( izΩ == izª )			*Edge(	cubeΩ )=E[ izª ];
		}else if(	iCO >=	tcª ){		if( izΩ <= inª )			*Edge(	cubeΩ )=E[ izª ];		/*	ablative w/ no highpass*/
				switch(	tcª		){	SwCASE_LOWPASS_1I(	/**/						/**/					*( (ui64*) cubeº ),	*( (ui64*) cubeΩ )	) 	}
								/*	^inline lowpass 		^no highpass				^no inclusions			^low passthrough	^inline output		*/	
		}else{/* ablative w/ highpass	*/	if( izΩ == izª )	 		*Edge(	cubeΩ )=E[ izª ];	//	printf("\n\x9Fsub NX1 ablative w/ highpass\n");
			if(		relΩ_c ){
				if(	relΩ_c< 0){		bs = ( -relΩ_c ) << 3;	hipa = *( (ui64*) cube ) >>bs;	}
				else{				bs =   relΩ_c	<< 3;	hipa = *( (ui64*) cube )<< bs;	}
				switch(	icª		){	SwCASE_XOVER_0Y(	hipa,					/**/					*( (ui64*) cubeº ),	*( (ui64*) cubeΩ )	) 	}
			}else{				/*	^crossover wye		^high passthrough, shifted	^no inclusions			^low passthrough	^wye output		*/
				switch(	icª		){	SwCASE_XOVER_0Y(	*( (ui64*) cube ),			/**/					*( (ui64*) cubeº ),	*( (ui64*) cubeΩ )	) 	}
		}		}				/*	^crossover wye		^high passthrough			^no inclusions			^low passthrough	^wye output		*/
			

		/*	[iC+0]:	PACK NEW Q-DATA				(ƒsub NX1)									*/
		if(		post_q	)	{				pΩ = cubeΩ +O[ ixª ];
									ICEPACK( pΩ, 	ixª, izª, inª,		cubeΩ );						
							}	/*	^re-pack modified q-data vectors [ ixª..inª ] in-situ					*/
	//	if( izΩ -ixº <1 ||trace ){ trace=1;	printf( "\r	NX1 exit	%s line %d\n", __FILE__, __LINE__ ); }
		}/*		so.			







		*/
#define dBUG_ASSERT_relΩ_q_GTEQ_oCS	if( O[ ixΩ ] < oC ){	cS=sprintf( aString, lightning ); cS+=sprintf( aString+CS, "\n!	impossible case for NX2L: ( O[ ix\xEA: %d]: %d ) < ( oC: %lld )\n\n", ixΩ, O[ixΩ], oC ); AvDBUG_PUSH( aString, cS );	}
	else if( 	/*****	ƒsub NX2x	*****/	tcª< 15	)		{ /* N cubes rebalance into two.	*/	iCx=iCª+1;	dBUGrackCALL(	2 );
		zcΩ =	tcª >>1;	ixΩ =	izΩ-	zcΩ;
				izº = 	ixΩ -1;			
		zcº =	izº -ixº;							cubeΩ =	cube;										dBUGmx( izΩ+4, izº, ixΩ );
		/*	do not shunt " cubeΩ = cube; " early on, because some of these cases will need to call "cubeΩ = SvGROW(...);"/	*/
		svΩ=sv;

/*NX2L*/	if(	/*****	ƒsub NX2L	*****/	izª< 	ixΩ ){	/* mod range contained in left fragment.	*/
			/*	read up to fragment boundary (ixΩ) if cube iC hasn't been read that far						*/
			if(							u<	ixΩ ) 	{				if( RW[ v ] == null )	$deIce_vKEI( $ea);
				if( ixª!=0xFFF )do	{		u=v++;		Oª[v] =Oª[u] +L[u];		/* nerf	*/	DeICE_vKEI( u, v );	
								} while(	u<	ixΩ );
				else  		do	{		u=v++;	/*	Oª[v] =Oª[u] +Lx[u]; */	/*nothin'	*/	DeICE_vKEI( u, v );	
								} while(	u<	ixΩ );	}												dBUG_NX2L;
		/*	[iCª ]: 	RESIZE LOW CUBE 					(ƒsub NX2L )								*/	
			if(		CSª	<  Oª[ ixΩ ]	)	{					SvCUR_set(	svª,	 	O[ ixª ]  	);	/* prevent copying obsolete data	*/
					/*	 expand cubeº	*/			cubeº =		SvGROW(	svª,	 			Oª[ ixΩ]+1 );	
			}else								cubeº =		SvPVbyte_nolen( svª );	cubeº[	Oª[ ixΩ] ]=0;	dBUGsvCUR( svª, Oª[ixΩ] );
					/* set Edge of cubeº*/	*Edge(	cubeº )=E[ izº];	SvCUR_set(	svª,	/*	CSº = */	Oª[ ixΩ] );

		/*	[iCª ]: 	SPLICE LOW CUBEº KEYBYTE SECTION		(ƒsub NX2L)								*/
		/*	In NX2L only, I skip a heinous lot of ctrl logic by copying already-assembled K[ ixº..izº ] mod+hp keybytes	*/
			;				char			posthpº_xc = izº - ixª;
			if( icª >0){			lpXen =	icª|(	posthpº_xc<< 3 );
				switch(		lpXen ){	SwCASE_LPXOVER_01T(		*( (ui64*) (K +ixº) ),		*( (ui64*) cubeº )	)	}
			}else{	/*				^lowpass crossover tee		^post+highpass src   	^lowpass + tee out	*/
				switch(	posthpº_xc ){	SwCASE_LOWPASS_1I(		*( (ui64*)( K +ixº ) ), 	*( (ui64*) cubeº )	)	}
				}				/*	^lowpass inline assignment	^definitive src			^low passthrough	*/	

		/*	[iCª ]:	RE-ENCODE LOW CUBE MODS			(ƒsub NX2L)								*/
				post_q	=Oª[ inª ] - Oª[ ixª ];  	pº=	cubeº +O[ ixª ];
			if(	post_q	)	{		ICEPACK( pº,	 	ixª, izª, inª,		cubeº );						
							}	/*	^re-pack vectors ixª..izª q-data to cubeº[ Oª[ ixª ]..Oª[ inª ]-1 ]		*/

		/*	[iCZ ]:	HIGH CUBE REFLOW and CROSSLOAD	(ƒsub NX2L )								*/
			if(			 O[	ixΩ ] >	oC ){	/* rebalance shifts pre-q high-to-low; highpass may crossload down	*/
				relΩ_q	=O[	ixΩ ] -	oC;  											CSΩ = CS - relΩ_q;

			    if(			 O[	ixΩ ] >O[	ixH ] )	{	hpº_o=16+O[	ixH ] -oC;
				hpº_q	=O[	ixΩ ] -O[	ixH ];	pº =	cubeº +	Oª[	ixH ];
									XLOAD(	pº,	hpº_o,	hpº_q,	cube,	cubeº	);
											}							hpΩ_q =	CSΩ-16;
			/*	Ω compaction	*/		ReFLOW_AC(	cube,	cubeΩ,	-relΩ_q,	hpΩ_q,	16,	16+relΩ_q,		__LINE__	);
			/* there is never highpass in pre-op low cube to crossload up		*/
			/* furthermore, high cube cannot expand in NX2L, it is all highpass	*/
			}else				{													CSΩ = CS;		dBUG_ASSERT_relΩ_q_GTEQ_oCS
								}							SvCUR_set(		svΩ,	CSΩ	);

		/*	[iCZ ]: 	UNSHIFT HIGH CUBE KEYBYTE SECTION	(ƒsub NX2L)								*/
			if(		oc<	I[ ixΩ ]	)	{	bs =( I[ ixΩ ] -oc )<< 3;	*( (ui64*) cubeΩ )>>= bs;
			}else if(	oc >I[ ixΩ ]	)	{	bs =( oc - I[ ixΩ ] )<< 3;	*( (ui64*) cubeΩ )<<= bs;
									}
			}																						
/*NX2H*/else if(	/*	ƒsub NX2H  	*****/	ixª >=	ixΩ )	{	/* mod range contained in right fragment.	*/
			cubeº = SvPVbyte_nolen( svª );				*Edge(	cubeº ) =E[ izº	];	

			post_xc	=		izª		-		ixª;
			xC		=	CS+oC-16;
			hpΩ_q	=		xC		-	O[	ixH	];
			CSΩ	=(	Oª[	inª	]	-	O[	ixΩ	]	)+16+hpΩ_q;
			relΩ_q	=		CSΩ	-		CS;
			relΩ_c	=		zcΩ		-		zc;
			lpΩ_c	=		ixª		-		ixΩ;
			lpΩ_q	=	O[	ixª	]	-	O[	ixΩ	];
			postΩ_q	=	Oª[	inª	]	-	Oª[	ixª	];	/* length of q data to be modified. 		only used in NX1, NX2L and NX2H	(where mod range is confined 	*/
																									dBUG_NX2H
		/*	UPDATE HI-CUBE [ iC ]						(ƒsub NX2H)									*/
		/*	[iCZ ]:	IN-SITU HIGHPASS REFLOW			(ƒsub NX2H)									*/
			if(			relΩ_q >0) {	/*	expand	*/				SvCUR_set(	svΩ, 	O[ ixª ]  	);	/*	prevent copying obsolete data	*/
		//	if(			relΩ_q >0) {	/*	expand	*/				SvCUR_set(	svΩ, 	16  	);		/*	try this instead!	*/
														cubeΩ =	SvGROW(	svΩ, 	CSΩ+1);			
									ReFLOW_DX(	cube,	cubeΩ,	relΩ_q, hpΩ_q,		CSΩ,	CS,		__LINE__ );
			}else if(		relΩ_q< 0) {	/*	compact	*/		cubeΩ =	cube;
									ReFLOW_AC(	cube,	cubeΩ,	relΩ_q, hpΩ_q,	16+Oª[ ixH]-O[ixΩ],	16+O[ ixH]-oC,	__LINE__ );
			}else		{			/*	shunt	*/		cubeΩ =	cube;								dBUGsvCUR( svΩ, CSΩ );
						} cubeΩ[ CSΩ ]=0;		pΩ 		=	cubeΩ+16; SvCUR_set(	svΩ, 	CSΩ );
											
#define dBUG_NX2H_ΩSw0	/*	cS=sprintf( aString, "\rNX2H \xEA SwCASE 0 lpXen: 0x%02X\n", lpXen ); AvDBUG_PUSH( aString, cS );	*/
#define dBUG_NX2H_ΩSw1	/*	cS=sprintf( aString, "\rNX2H \xEA SwCASE 1 lpXen: 0x%02X\n", lpXen ); AvDBUG_PUSH( aString, cS );	*/
#define dBUG_NX2H_ΩSw2	/*	cS=sprintf( aString, "\rNX2H \xEA SwCASE 2 lpXen: 0x%02X\n", lpXen); AvDBUG_PUSH( aString, cS );	*/
		/*	[ Ω ]: 	SPLICE KEYBYTE SECTION			(ƒsub NX2H)									*/
		/*	cross high half of modified key data (from K) with passthrough (from char * cubeº)					*/
						lpXen	=	lpΩ_c| ( post_xc<< 3 );
			if(		zc == icO	){	/*	no high passthrough;	izª is the new end			Edge changes -->	*/	dBUG_NX2H_ΩSw0								*Edge( cubeΩ )	= E[ izª ];
				switch(	lpXen	){	SwCASE_LPXOVER_01Y( *( (ui64*) ( K +ixΩ ) ),							*( (ui64*)(cubeº+I[ ixΩ])), *( (ui64*) cubeΩ )  )  }
			//						^lowpass xover wye	^high inclusion src								^low passthrough src	^ wye output
			}else if(	relΩ_c==0 ){	/*	high passthrough not shifted										*/	dBUG_NX2H_ΩSw1								*Edge( cubeΩ )	= *Edge( cube );
				switch(	lpXen	){	SwCASE_XXOVER_01W(	*( (ui64*) cube ),			*( (ui64*)( K +ixΩ ) ),	*( (ui64*)(cubeº+I[ ixΩ])), *( (ui64*) cubeΩ )  )  }
								/*	^dbl xover dbl wye		^high passthrough			^endo inclusion src		^low passthrough src	^double-wye output	*/
			}else{	/*	shift		*/																	dBUG_NX2H_ΩSw0								*Edge( cubeΩ )	= *Edge( cube );
				if(	relΩ_c >0	){	bs =   relΩ_c	<< 3;	hipa = *( (ui64*) cube )<< bs;	}
				else{				bs =	(-relΩ_c)	<< 3;	hipa = *( (ui64*) cube ) >>bs;	}
				switch(	lpXen	){	SwCASE_XXOVER_01W(	hipa,  					*( (ui64*)( K +ixΩ ) ),	*( (ui64*)(cubeº+I[ ixΩ])), *( (ui64*) cubeΩ )  )  }
			}					/*	^dbl xover dbl wye		^high passthrough, shifted	^endo inclusion src		^low passthrough src	^double-wye output	*/

		/*	[iCZ ]: 	CROSSLOAD LP & ENCODE MODS	(ƒsub NX2H)									*/
			if(	lpΩ_q	)	{		XLOAD(	pΩ,		O[ixΩ],	lpΩ_q,	cubeº,	cubeΩ	);
							}	/*	^crossload (lpΩ_q) low-pass bytes from *(cube+O[ ixΩ ]) to *pΩ			*/
			if(	postΩ_q	)	{		ICEPACK( pΩ, 	ixª, izª, inª,				cubeΩ	);
							}	/*	^re-pack modified q-data vectors ixΩ..izª to cubeΩ[ 16+lpΩ_q..16+lpΩ_q+postΩ_q-1 ] 	*/

		/*	UPDATE LOW CUBE [iCª ]					(ƒsub NX2H)									*/
									MOD_CUBE_I_AS_LPASS(	ixΩ );
		}
/*NX2M*/else		/*	ƒsub NX2M	*****/					{	/* mod range across both fragments.		*/
			cubeº = SvPVbyte_nolen( svª );			*Edge(	cubeº ) =E[ izº	];
			xC		= oC+CS-16;
		//	preΩ_xc	= 		icO		-(	I[	ixΩ	]-oc);
		//	preΩ_xc	= oc	?	icO:	icO	-		icª;	//		printf("\n NX2M pre\xEA_xc verification %s line %d\n", __FILE__, __LINE__ );
			postΩ_xc = 		izª		-		ixΩ;		//	relΩ_c	=		postΩ_xc	-	preΩ_xc;
			postΩ_q	=	Oª[	inª	]	-	Oª[	ixΩ	];	// from NX1:	relΩ_c	=		izª	-ixº	-		icO;
			hpΩ_c	=		zc		-		icO;			relΩ_c	=		zcΩ		-		zc;
			hpΩ_q	=		xC		-	O[	ixH	];		/* high passthrough q-bytes	*/	
			CSΩ	= 16+ postΩ_q +hpΩ_q;					/* the one that works?  idk pls no hurt code monkey	*/
			relΩ_q	=		CSΩ	-		CS;														dBUG_NX2M
		//	preΩ_q	=	O[	ixH	]	-		oC;
		//	relΩ_q	=		postΩ_q	-		preΩ_q;		/* alt. relΩ_q calc, dependent on preΩ_q		*/

		/*	[iCZ ]:	IN-SITU HIGH CUBE HIGHPASS REFLOW	(ƒsub NX2M)								*/
			if(			relΩ_q >0 ){	/*	expand	*/				SvCUR_set(	svΩ, 	O[ ixª ]  	);	/* prevent copying obsolete data	*/
														cubeΩ =	SvGROW(	svΩ, 	CSΩ+1);			
									ReFLOW_DX(	cube,	cubeΩ,	relΩ_q, hpΩ_q, CSΩ,				CS,				__LINE__ );
			}else if(		relΩ_q< 0 ){	/*	compact	*/		cubeΩ =	cube;
									ReFLOW_AC(	cube,	cubeΩ,	relΩ_q, hpΩ_q, 16+Oª[ ixH]-Oª[ixΩ],	16+O[ ixH]-oC,	__LINE__ );
			}else		{			/*	shunt	*/		cubeΩ =	cube;								dBUGsvCUR( svΩ, CSΩ );
						}			cubeΩ[ CSΩ ]=0;				SvCUR_set(	svΩ, 	CSΩ );
			
		/*	[iCZ ]:	SPLICE KEYBYTE SECTION				(ƒsub NX2M)								*/
		/*			crossover endogenous data with high passthrough data, in-situ							*/
			if( hpΩ_c ){		enXhp =	postΩ_xc| ( hpΩ_c<< 3 );										/*	*Edge( cubeΩ ) = *Edge( cube ); 	Edge of [iC] unchanged	*/
				if(		relΩ_c ){	/*	can't use a pointer+index here; index may underrun pointer.	*/
					if(	relΩ_c< 0){	bs = ( -relΩ_c ) << 3;	hipa = *( (ui64*) cube ) >>bs;	}
					else{			bs =   relΩ_c	<< 3;	hipa = *( (ui64*) cube )<< bs;	}
					switch(	enXhp ){	SwCASE_LPXOVER_10Y( hipa,				 	*( (ui64*)( K +ixΩ ) ),	*( (ui64*) cubeΩ )  )  	}			
				}else{			/*	^lowpass crossover wye	 ^high passthrough, shifted	^low inclusion src		^wye output		*/	
					switch(	enXhp ){	SwCASE_LPXOVER_10Y( *( (ui64*) cube ),		 	*( (ui64*)( K +ixΩ ) ),	*( (ui64*) cubeΩ )  )  	}	
					}			/*	^lowpass crossover wye	 ^high passthrough			^low inclusion src		^wye output		*/	
			}else{	
				switch(	postΩ_xc ){	SwCASE_LOWPASS_1I(							*( (ui64*)( K +ixΩ ) ),	*( (ui64*) cubeΩ )	)	}*Edge( cubeΩ ) = E[ izª ];	/*	Edge changed			*/	
				}				/*	^lowpass inline assignment						^definitive src			^low passthrough	*/	
			if(		postΩ_q )	{			pΩ = cubeΩ+16;
									iCEpACK( pΩ,	ixΩ, izª, inª,		cubeΩ );
							}	/*	^re-pack modified q-data vectors ixΩ..izª to cubeΩ[ 16..16+postΩ_q-1 ]	*/									\

		/*	UPDATE LO-CUBE [ iCª ]							(ƒsub NX2M)								*/
									MOD_CUBE_I_AS_LPASSxMODS( 	ixΩ);							
			cubeΩ[ CSΩ	] = 0;																		
			}
		}/*




*/
	else if( 	/*****	ƒsub NX3	*****/	tcª< 22	)		{ /* N cubes rebalance into three.	*/	iCx=iCª+1;	dBUGrackCALL(	3 );
	//	if( izΩ -ixº <1 || trace ){ trace=1;	printf( "\r	NX3 enter	%s line %d\n",  __FILE__, __LINE__ ); }
		/*	*	*	*	*	*	*	*	*	*	*	*/	ncª	= tcª +1;
		/*	*	*	*	*	*	*	*	*	*/	zcΩ = (	ncª /3) -1;		/* 4..7  */
		/*	*	*	*	*	*	*/	ixΩ = izΩ -	zcΩ;
		/*	*	*	*/	iz¹ =			ixΩ -1;		
		/*	*	*	*	*/	ncⁿ	=(	ixΩ -ixº ) >>1;
		zc¹ =				ncⁿ -1;	/* 4..7  */ /* not used!  seriously! not in NX3, NX4, 1x3, or 1x4! */
		/*	*/	izº =		iz¹  -	ncⁿ;		/* 4..7  */ /* only used in NX4 to set "*Edge(	cubeº ) =E[ izº	];".  */
		zcº =	izº - ixº;
		ix¹ = 	izº +1;
																									dBUG_NX3_XCª_SW
																									dBUGmx( izΩ+4, ix¹, iz¹ );
	//	cS=sprintf( aString, "\n ix\xA7/iz\xA7, zc\xA7: %d/%d, %d	ix1/iz1, zc1: %d/%d, %d	ix\xEA/iz\xEA( iz\xEA), zc\xEA: %d/%d, %d\n\n", ixº,izº, zcº,  ix¹, iz¹, zc¹, ixΩ, izΩ, zcΩ );	AvDBUG_PUSH( aString, cS );
	/*	read ahead to last fragment boundary if cursor (u) hasn't read that far	*/
		if(								u< ixΩ )	{					if( RW[ v ] == null )	$deIce_vKEI( $ea);
			if( ixª!=0xFFF )  	do	{		u= v++;		Oª[v] =Oª[u] +L[u];					DeICE_vKEI( u, v );	
								} while(	u< ixΩ );
			else				do	{		u= v++;	/*	Oª[v] =Oª[u] +Lx[u];	*/			DeICE_vKEI( u, v );	
								} while(	u< ixΩ );	}
		cubeº = SvPVbyte_nolen( svª );						*Edge(	cubeº ) = E[ izº ];

		/*	CREATE:	MEDIAL CUBE [iC+1] 				(ƒsub NX3)									*/
		if( ixª >ix¹ ){ /* lowpass ix¹..ixª-1	*/	CS¹ = 16 +Oª[ ixΩ ] - O[ ix¹ ];
			sv¹		= newSVpvz(	0x6 |	CS¹	);														dBUGsvCUR( sv¹, CS¹ );
			SvCUR_set(				sv¹,	CS¹	);
			cube¹  	= SvPVbyte_nolen(	sv¹	);	p¹  = cube¹ +16;											*Edge( cube¹ ) = E[ iz¹ ];
			;		post¹_q	=	Oª[	ixΩ ]	-	Oª[	ixª	];
			;		lp¹_c	=		ixª	  	-		ix¹;
			;		lp¹_q	=	O[	ixª	]	-	O[	ix¹	];
			if(		lp¹_q )	{		XLOAD(	p¹,	O[	ix¹	], lp¹_q,	cubeº,	cube¹ );
							}	/*	^crossload (lp¹_q) low-pass bytes from *(cube+O[ ix¹ ] ) to *p¹			*/
			;							post¹_xc = iz¹ -ixª;
			;			lpXen=	lp¹_c| (	post¹_xc<< 3 );
			switch(		lpXen	){	SwCASE_LPXOVER_01Y( *( (ui64*) ( K +ix¹ ) ),							*( (ui64*)( cubeº+ I[ix¹] ) ),	*( (ui64*) cube¹ ) 	)  }
								/*	^lowpass xover wye	^high inclusion src								^low passthrough src		^ wye output		*/
			if(		post¹_q )	{		iCEPACK( p¹, 	ixª, iz¹, ixΩ,				cube¹ );
							}	/*	^re-pack modified q-data vectors ixª..iz¹ to cube¹[ 16..16+post¹_q-1 ]  	*/

		/*	[iC1 ]:	MEDIAL CUBES WILL NEVER CONTAIN BOTH LOWPASS & HIGHPASS, NOR JUST LOWPASS	*/
		/*			High and low passthrough never crossover when there are (3) or more output cubes.		*/
		/*			This is by architectural design, and it is true as long as:									*/
		/*				· 'X1 & 'X2 handle all cases where tcª< 14.										*/
		/*				· The RACK macro is consistently applied to reject leading unmodified cubes.			*/
		/*																						*/
		/*	NOTE:	Up to 2026-09-10, trailing unmodified cubes are not trimmed out of the cube run.			*/
		/*			ReICEuO and ReICEuOx are applied discriminatingly to avoid re-encoding unmodified vectors,	*/
		/*			but after the point of mark-in (MkIn), unmodified vectors are written-through indiscriminately.	*/
		/*			I have no plan to implement further stringency, because in my estimation:				*/
		/*																						*/
		/*				· The general currency of such architectural tradeoffs should be the "unit cube".		*/
		/*				· The real dead load of writing when no write is necessary is already eliminated.  		*/
		/*				· The remaining dead load should be somewhat avoidable at the application layer.		*/

		/*	[iC1 ]:	ƒsub NX3-xBx:	MEDIAL CUBE¹ IS LOWPASS & MODS (section B)						*/	ƒSUB¹_B
			if(	izª< ixΩ )		{		MOD_CUBE_Ω_AS_HIGHPASS();										ƒSUBΩ_E
			}else  			{		MOD_CUBE_Ω_AS_MODSxHPASS();									ƒSUBΩ_D
							}		MOD_CUBE_I_AS_LPASS(	ix¹ );										ƒSUBº_A;

		}else{ /* no lowpass */				CS¹ = 16 +Oª[ ixΩ ] - Oª[ ix¹ ];	//	printf("\n CS¹=16 +( O\xA6[ ix\xEA: %d ]: %d ) - ( O\xA6[ ix\xB9: %d ]: %d );\n\n", ixΩ, Oª[ixΩ], ix¹, Oª[ ix¹ ] );
			sv¹		= newSVpvz(	0x6 |	CS¹	);														dBUGsvCUR( sv¹, CS¹ );
			SvCUR_set(				sv¹,	CS¹	);
			cube¹  	= SvPVbyte_nolen(	sv¹	);	p¹  = cube¹ +16;											*Edge( cube¹ ) = E[ iz¹ ];

		//	if( izª >=iz¹ )	/*   highpass	izª+1..iz¹		*/	assert( ixª<= ix¹ )	/*no lowpass					*/
		//	else			/*no highpass				*/	assert( ixª >ix¹ )	/*   lowpass	ix¹..ixª-1			*/
		/*	[iC1 ]:	ƒsub NX3-xDx:	MEDIAL CUBE¹ IS MODS & HIGHPASS (section E)   					*/	
			if( izª< iz¹)	{																			ƒSUB¹_D
				;	hp¹_c	=		ixΩ		-		ixH;
				;	pre¹_xc	=	I[	ixH	]-1	-		oc;		/*<	"	...up to but not including the 1st char of the 1st highpass vector ( O[ ixH ]-1 ), 	*/ 
				;	post¹_xc	=		izª		-		ix¹;		/*		from the 1st char of pre-op cube Ω ( oc ).	"							*/
				;	rel¹_c	= 		post¹_xc	-		pre¹_xc;
				;	hp¹_o	=16+O[	ixH	]	-		oC;
				;	hp¹_q	=	O[	ixΩ	]	-	O[	ixH	];
				;	post¹_q	=	Oª[	inª	]	-	Oª[	ix¹	];
				;			enXhp=	post¹_xc	| (		hp¹_c<< 3 );
				if(	rel¹_c ){
				    if(	rel¹_c< 0){		bs = ( -rel¹_c )	<< 3;	hipa = *( (ui64*) cube ) >>bs;	}
				    else{				bs =   rel¹_c	<< 3;	hipa = *( (ui64*) cube )<< bs;	}
				    switch(		enXhp ){	SwCASE_LPXOVER_10Y( hipa,					*( (ui64*)( K +ix¹ ) ), 	*( (ui64*) cube¹ )  )  }
				}else{			/*	^lowpass crossover wye	^high passthrough, shifted	^low inclusion src		^wye output		*/
				    switch( 	enXhp ){	SwCASE_LPXOVER_10Y( *( (ui64*) cube ),		 	*( (ui64*)( K +ix¹ ) ), 	*( (ui64*) cube¹ )  )  }	
				    }				/*	^lowpass crossover wye	 ^high passthrough			^low inclusion src		^wye output		*/	

				if(	post¹_q )	{		iCEpACK( p¹, 	ix¹,	izª,	inª,					cube¹ );
							}	/*	^re-pack modified q-data vectors ix¹..izª to cube¹[ 16..16+post¹_q-1 ]  	*/
				if(	hp¹_q )	{		XLOAD(	p¹,	hp¹_o,		hp¹_q,	cube,	cube¹ );
							}	/*	^crossload (hp¹_q) high-pass bytes from *(cube+O[ ixH ] ) to *p¹			*/
				/* after XLOAD:	*/	MOD_CUBE_Ω_AS_HIGHPASS();										ƒSUBΩ_E

		/*	[iC1 ]:	ƒsub NX3c:	MEDIAL CUBE¹ IS ALL MODS 	(section C)   						*/
			}else{	switch( iz¹-ix¹ ){	SwCASE_LOWPASS_1I(							*( (ui64*)( K +ix¹ ) ), 	*( (ui64*) cube¹ )  )  }
								/*	^inline lowpass								^definitive src			^lowpass out		*/
				;	post¹_q	=	Oª[	ixΩ	]	-	Oª[	ix¹	];											
				if(	post¹_q )	{		iCEPACK( p¹, 		ix¹, iz¹, ixΩ,			cube¹ );
							}	/*	^re-pack modified q-data vectors ix¹..iz¹ to cube¹[ 16..16+post¹_q-1 ]  	*/	ƒSUB¹_C
				if( izª< ixΩ )	{		MOD_CUBE_Ω_AS_HIGHPASS();										ƒSUBΩ_E
				}else  		{		MOD_CUBE_Ω_AS_MODSxHPASS();									ƒSUBΩ_D
				}			}
	/*	UPDATE LO-CUBE [ iCª ]						(ƒsub NX3-Cxx)   								*/
			if( ixª >izº )	{			MOD_CUBE_I_AS_LPASS(		ix¹ );									ƒSUBº_A;
			}else 		{			MOD_CUBE_I_AS_LPASSxMODS(	ix¹ );									ƒSUBº_B
			}			}

		cube¹[ CS¹	] =0;		AvPOST( iCª, sv¹	); 														dBUG_NX3
															}/*






*/
	else if( 	/*****	ƒsub NX4/N	*****/	tcª< 512	)		{ /* One cube splits into four plus.	*/	iCx=iCª+1;	dBUGrackCALL(	4 );
	//	if( izΩ -ixº <1 || trace ){ trace=1;	printf( "\r	NXN enter	%s line %d\n",  __FILE__, __LINE__ ); }
		int						endo_C=(		tcª /7 )-3;													dBUGnCª
					endo_c	=	endo_C *7;																	
					exo_c	=	tcª %7;

//		if( iCx )	{
		if( ixº ) switch(	exo_c ){								/*	zcⁿ=6;	*/
	/* 6, 6; 5, 5 */	case 0:	zcº=5; zc¹=5; zc²=4; zcΩ=4;	ix¹=ixº+6;	iz¹=ixº+11;	ixⁿ=ixº+12;	izⁿ=ixº+18;	ix²=12+ixº+endo_c;	ixΩ=17+ixº+endo_c;	break;
	/* 6, 6; 6, 5 */	case 1:	zcº=5; zc¹=5; zc²=5; zcΩ=4;	ix¹=ixº+6;	iz¹=ixº+11;	ixⁿ=ixº+12;	izⁿ=ixº+18;	ix²=12+ixº+endo_c;	ixΩ=18+ixº+endo_c;	break;
	/* 6, 6; 6, 6 */	case 2:	zcº=5; zc¹=5; zc²=5; zcΩ=5;	ix¹=ixº+6;	iz¹=ixº+11;	ixⁿ=ixº+12;	izⁿ=ixº+18;	ix²=12+ixº+endo_c;	ixΩ=18+ixº+endo_c;	break;
	/* 7, 6; 6, 6 */	case 3:	zcº=6; zc¹=5; zc²=5; zcΩ=5;	ix¹=ixº+7;	iz¹=ixº+12;	ixⁿ=ixº+13;	izⁿ=ixº+19;	ix²=13+ixº+endo_c;	ixΩ=19+ixº+endo_c;	break;
	/* 7, 7; 6, 6 */	case 4:	zcº=6; zc¹=6; zc²=5; zcΩ=5;	ix¹=ixº+7;	iz¹=ixº+13;	ixⁿ=ixº+14;	izⁿ=ixº+20;	ix²=14+ixº+endo_c;	ixΩ=20+ixº+endo_c;	break;
	/* 7, 7; 7, 6 */	case 5:	zcº=6; zc¹=6; zc²=6; zcΩ=5;	ix¹=ixº+7;	iz¹=ixº+13;	ixⁿ=ixº+14;	izⁿ=ixº+20;	ix²=14+ixº+endo_c;	ixΩ=21+ixº+endo_c;	break;
	/* 7, 7; 7, 7 */	case 6:	zcº=6; zc¹=6; zc²=6; zcΩ=6;	ix¹=ixº+7;	iz¹=ixº+13;	ixⁿ=ixº+14;	izⁿ=ixº+20;	ix²=14+ixº+endo_c;	ixΩ=21+ixº+endo_c;	break;
		}else switch(	exo_c ){								/*	zcⁿ=6;	*/
	/* 6, 6; 5, 5 */	case 0:	zcº=5; zc¹=5; zc²=4; zcΩ=4;	ix¹=6;	iz¹=11;		ixⁿ=12;		izⁿ=18;		ix²=12+endo_c;	ixΩ=17+endo_c;	break;
	/* 6, 6; 6, 5 */	case 1:	zcº=5; zc¹=5; zc²=5; zcΩ=4;	ix¹=6;	iz¹=11;		ixⁿ=12;		izⁿ=18;		ix²=12+endo_c;	ixΩ=18+endo_c;	break;
	/* 6, 6; 6, 6 */	case 2:	zcº=5; zc¹=5; zc²=5; zcΩ=5;	ix¹=6;	iz¹=11;		ixⁿ=12;		izⁿ=18;		ix²=12+endo_c;	ixΩ=18+endo_c;	break;
	/* 7, 6; 6, 6 */	case 3:	zcº=6; zc¹=5; zc²=5; zcΩ=5;	ix¹=7;	iz¹=12;		ixⁿ=13;		izⁿ=19;		ix²=13+endo_c;	ixΩ=19+endo_c;	break;
	/* 7, 7; 6, 6 */	case 4:	zcº=6; zc¹=6; zc²=5; zcΩ=5;	ix¹=7;	iz¹=13;		ixⁿ=14;		izⁿ=20;		ix²=14+endo_c;	ixΩ=20+endo_c;	break;
	/* 7, 7; 7, 6 */	case 5:	zcº=6; zc¹=6; zc²=6; zcΩ=5;	ix¹=7;	iz¹=13;		ixⁿ=14;		izⁿ=20;		ix²=14+endo_c;	ixΩ=21+endo_c;	break;
	/* 7, 7; 7, 7 */	case 6:	zcº=6; zc¹=6; zc²=6; zcΩ=6;	ix¹=7;	iz¹=13;		ixⁿ=14;		izⁿ=20;		ix²=14+endo_c;	ixΩ=21+endo_c;	break;
			}									izº=ix¹-1;							iz² =	ixΩ-1;	dBUGmx( izΩ+4, ix¹, iz² );


//		if( iCx ){	/*	const char	zcⁿ=6;	*/
//			if( ixº )	switch( exo_c )	{
//	/* 6, 6; 5, 5 */	case 0:	zcº=5; zc¹=5; zc²=4; zcΩ=4;	ix¹=ixº+6;	iz¹=ixº+11;		ixⁿ=iz¹+1;	izⁿ=ixº+18;	ix²=ixⁿ+endo_c;	ixΩ=17+ixº	+endo_c;	break;
//	/* 6, 6; 6, 5 */	case 1:	zcº=5; zc¹=5; zc²=5; zcΩ=4;	ix¹=ixº+6;	iz¹=ixº+11;		ixⁿ=iz¹+1;	izⁿ=ixº+18;	ix²=ixⁿ+endo_c;	ixΩ=izⁿ		+endo_c;	break;
//	/* 6, 6; 6, 6 */	case 2:	zcº=5; zc¹=5; zc²=5; zcΩ=5;	ix¹=ixº+6;	iz¹=ixº+11;		ixⁿ=iz¹+1;	izⁿ=ixº+18;	ix²=ixⁿ+endo_c;	ixΩ=izⁿ		+endo_c;	break;
//	/* 7, 6; 6, 6 */	case 3:	zcº=6; zc¹=5; zc²=5; zcΩ=5;	ix¹=ixº+7;	iz¹=ixº+12;		ixⁿ=iz¹+1;	izⁿ=ixº+19;	ix²=ixⁿ+endo_c;	ixΩ=izⁿ		+endo_c;	break;
//	/* 7, 7; 6, 6 */	case 4:	zcº=6; zc¹=6; zc²=5; zcΩ=5;	ix¹=ixº+7;	iz¹=ixº+13;		ixⁿ=iz¹+1;	izⁿ=ixº+20;	ix²=ixⁿ+endo_c;	ixΩ=izⁿ		+endo_c;	break;
//	/* 7, 7; 7, 6 */	case 5:	zcº=6; zc¹=6; zc²=6; zcΩ=5;	ix¹=ixº+7;	iz¹=ixº+13;		ixⁿ=iz¹+1;	izⁿ=ixº+20;	ix²=ixⁿ+endo_c;	ixΩ=21+ixº	+endo_c;	break;
//	/* 7, 7; 7, 7 */	case 6:	zcº=6; zc¹=6; zc²=6; zcΩ=6;	ix¹=ixº+7;	iz¹=ixº+13;		ixⁿ=iz¹+1;	izⁿ=ixº+20;	ix²=ixⁿ+endo_c;	ixΩ=21+ixº	+endo_c;	break;
//			}else	switch( exo_c )	{
//	/* 6, 6; 5, 5 */	case 0:	zcº=5; zc¹=5; zc²=4; zcΩ=4;	ix¹=6;	iz¹=11;			ixⁿ=12;	izⁿ=18;		ix²=12+endo_c;	ixΩ=17		+endo_c;	break;
//	/* 6, 6; 6, 5 */	case 1:	zcº=5; zc¹=5; zc²=5; zcΩ=4;	ix¹=6;	iz¹=11;			ixⁿ=12;	izⁿ=18;		ix²=12+endo_c;	ixΩ=18		+endo_c;	break;
//	/* 6, 6; 6, 6 */	case 2:	zcº=5; zc¹=5; zc²=5; zcΩ=5;	ix¹=6;	iz¹=11;			ixⁿ=12;	izⁿ=18;		ix²=12+endo_c;	ixΩ=18		+endo_c;	break;
//	/* 7, 6; 6, 6 */	case 3:	zcº=6; zc¹=5; zc²=5; zcΩ=5;	ix¹=7;	iz¹=12;			ixⁿ=13;	izⁿ=19;		ix²=13+endo_c;	ixΩ=19		+endo_c;	break;
//	/* 7, 7; 6, 6 */	case 4:	zcº=6; zc¹=6; zc²=5; zcΩ=5;	ix¹=7;	iz¹=13;			ixⁿ=14;	izⁿ=20;		ix²=14+endo_c;	ixΩ=20		+endo_c;	break;
//	/* 7, 7; 7, 6 */	case 5:	zcº=6; zc¹=6; zc²=6; zcΩ=5;	ix¹=7;	iz¹=13;			ixⁿ=14;	izⁿ=20;		ix²=14+endo_c;	ixΩ=21		+endo_c;	break;
//	/* 7, 7; 7, 7 */	case 6:	zcº=6; zc¹=6; zc²=6; zcΩ=6;	ix¹=7;	iz¹=13;			ixⁿ=14;	izⁿ=20;		ix²=14+endo_c;	ixΩ=21		+endo_c;	break;
//									}
//		}else{	
//			if( ixº )	switch( exo_c )	{
//	/* 6, 6; 5, 5 */	case 0:	zcº=5; zc¹=5; zc²=4; zcΩ=4;	ix¹=ixº+6;	iz¹= izⁿ= ixº+11;	ixⁿ=					ix²=iz¹+1;			ixΩ=17+ixº	+endo_c;	break;
//	/* 6, 6; 6, 5 */	case 1:	zcº=5; zc¹=5; zc²=5; zcΩ=4;	ix¹=ixº+6;	iz¹= izⁿ= ixº+11;	ixⁿ=					ix²=iz¹+1;			ixΩ=18+ixº	+endo_c;	break;
//	/* 6, 6; 6, 6 */	case 2:	zcº=5; zc¹=5; zc²=5; zcΩ=5;	ix¹=ixº+6;	iz¹= izⁿ= ixº+11;	ixⁿ=					ix²=iz¹+1;			ixΩ=18+ixº	+endo_c;	break;
//	/* 7, 6; 6, 6 */	case 3:	zcº=6; zc¹=5; zc²=5; zcΩ=5;	ix¹=ixº+7;	iz¹= izⁿ= ixº+12;	ixⁿ=					ix²=iz¹+1;			ixΩ=19+ixº	+endo_c;	break;
//	/* 7, 7; 6, 6 */	case 4:	zcº=6; zc¹=6; zc²=5; zcΩ=5;	ix¹=ixº+7;	iz¹= izⁿ= ixº+13;	ixⁿ=					ix²=iz¹+1;			ixΩ=20+ixº	+endo_c;	break;
//	/* 7, 7; 7, 6 */	case 5:	zcº=6; zc¹=6; zc²=6; zcΩ=5;	ix¹=ixº+7;	iz¹= izⁿ= ixº+13;	ixⁿ=					ix²=iz¹+1;			ixΩ=21+ixº	+endo_c;	break;
//	/* 7, 7; 7, 7 */	case 6:	zcº=6; zc¹=6; zc²=6; zcΩ=6;	ix¹=ixº+7;	iz¹= izⁿ= ixº+13;	ixⁿ=					ix²=iz¹+1;			ixΩ=21+ixº	+endo_c;	break;
//			}else	switch( exo_c )	{
//	/* 6, 6; 5, 5 */	case 0:	zcº=5; zc¹=5; zc²=4; zcΩ=4;	ix¹=6;	iz¹= izⁿ= 11;		ixⁿ=					ix²=12;			ixΩ=17;				break;
//	/* 6, 6; 6, 5 */	case 1:	zcº=5; zc¹=5; zc²=5; zcΩ=4;	ix¹=6;	iz¹= izⁿ= 11;		ixⁿ=					ix²=12;			ixΩ=18;				break;
//	/* 6, 6; 6, 6 */	case 2:	zcº=5; zc¹=5; zc²=5; zcΩ=5;	ix¹=6;	iz¹= izⁿ= 11;		ixⁿ=					ix²=12;			ixΩ=18;				break;
//	/* 7, 6; 6, 6 */	case 3:	zcº=6; zc¹=5; zc²=5; zcΩ=5;	ix¹=7;	iz¹= izⁿ= 12;		ixⁿ=					ix²=13;			ixΩ=19;				break;
//	/* 7, 7; 6, 6 */	case 4:	zcº=6; zc¹=6; zc²=5; zcΩ=5;	ix¹=7;	iz¹= izⁿ= 13;		ixⁿ=					ix²=14;			ixΩ=20;				break;
//	/* 7, 7; 7, 6 */	case 5:	zcº=6; zc¹=6; zc²=6; zcΩ=5;	ix¹=7;	iz¹= izⁿ= 13;		ixⁿ=					ix²=14;			ixΩ=21;				break;
//	/* 7, 7; 7, 7 */	case 6:	zcº=6; zc¹=6; zc²=6; zcΩ=6;	ix¹=7;	iz¹= izⁿ= 13;		ixⁿ=					ix²=14;			ixΩ=21;				break;
//			}						}		izº=	ix¹-1;												iz² =	ixΩ-1;	dBUGmx( izΩ+4, ix¹, iz² );


	/*	read ahead to last fragment boundary if cursor (u) hasn't read that far	*/
		if(								u< ixΩ )	{				if( RW[ v ] == null )	$deIce_vKEI( $ea);
		/*	if( ixª!=0xFFF)		do	{		u= v++;		Oª[v] =Oª[u] +L[u];				DeICE_vKEI( u, v );	
								} while(	u< ixΩ );
			else	*/			do	{		u= v++;		Oª[v] =Oª[u] +L[u];
													O[v]	=O[u] +L[u];				DeICE_vKEI( u, v );	
								} while(	u< ixΩ );	}
		cubeº = SvPVbyte_nolen( svª );		*Edge(	cubeº ) =E[ izº	];

		/*	[iC+1]:	ƒsub NXN-xBxx:	NEW CUBE¹ AS LOWPASS x MODS								*/
		if( ixª >ix¹ ){						CS¹ = 16 +Oª[ ixⁿ ] - O[ ix¹ ];										ƒSUB¹_B	dBUGsvCUR( sv¹, CS¹ );
			sv¹		= newSVpvz(	0x6 |	CS¹	);								
			SvCUR_set(				sv¹,	CS¹	);
			cube¹  	= SvPVbyte_nolen(	sv¹	);	p¹  = cube¹ +16;											*Edge( cube¹ )= E[ iz¹ ];
			;		lp¹_c	=		ixª		-		ix¹;
			;		lp¹_q	=	O[	ixª	]	-	O[	ix¹	];
			if(		lp¹_q )	{		XLOAD(	p¹,	O[	ix¹	],	lp¹_q,	cubeº,	cube¹ );
							}	/*	^crossload (lp¹_q) low-pass bytes from *(cubeº+O[ ix¹ ] ) to *p¹			*/
											post¹_xc = iz¹ -ixª;
							lpXen=	lp¹_c| (	post¹_xc<< 3 );
					switch(	lpXen){	SwCASE_LPXOVER_01Y( *( (ui64*) ( K +ix¹ ) ),							*( (ui64*)(cubeº+I[ix¹] )),	*( (ui64*) cube¹ )  )  }
								/*	^lowpass xover wye	^high inclusion src								^low passthrough src	^ wye output			*/
			;		post¹_q	=	Oª[	ixⁿ	]	-	Oª[	ixª	];
			if(		post¹_q )	{		iCEpACK( p¹, 	ixª,	iz¹, 	ixⁿ,				cube¹ );
							}	/*	^re-pack modified q-data vectors ixª..iz¹ to cube¹[ 16..16+post¹_q-1 ]  	*/
									MOD_CUBE_I_AS_LPASS(	ix¹ );										ƒSUBº_A

		/*	[iC+1]:	ƒsub NXN-xCxx:	NEW CUBE¹ AS MODS 											*/
		}else{							CS¹ = 16 +Oª[ ixⁿ ] - Oª[	ix¹ ];										ƒSUB¹_C;	dBUGsvCUR( sv¹, CS¹ );
			sv¹		= newSVpvz(	0x6 |	CS¹	);														
			SvCUR_set(				sv¹,	CS¹	);
			cube¹  	= SvPVbyte_nolen(	sv¹	);	p¹  = cube¹ +16;											*Edge( cube¹ ) = E[ iz¹ ];
					switch( iz¹-ix¹){	SwCASE_LOWPASS_1I( /* [ no high part ] */			*( (ui64*)( K +ix¹ ) ),	*( (ui64*) cube¹ )  )  }
								/*	^inline lowpass								^definitive src			^lowpass out		*/
			;		post¹_q	=	Oª[	ixⁿ	]	 -	Oª[	ix¹	];
			if(		post¹_q )	{		iCEpACK( p¹, 	ix¹,	iz¹, 	ixⁿ,				cube¹ );
							}	/*	^re-pack modified q-data vectors ix¹..iz¹ to cube¹[ 16..16+post¹_q-1 ]  	*/

			if( ixª==ix¹  )		{		MOD_CUBE_I_AS_LPASS(		ix¹ );									ƒSUBº_A
			}else 			{		MOD_CUBE_I_AS_LPASSxMODS(	ix¹ );									ƒSUBº_B
			}				}
		cube¹[ CS¹	] = 0;			AvPOST( iCª, sv¹ );													

		/*	[iC+1]:	ƒsub NXN-xxDx: 	NEW CUBE² AS MODS x HIGHPASS								*/
		if( izª< iz² ){																					ƒSUB²_D;
			;		hp²_c	=		ixΩ   	-		ixH;
			;		pre²_xc	=	I[	ixH	]-1	-		oc;		/*<	"	...up to but not including the 1st char of the 1st highpass vector ( O[ ixH ]-1 ), 	*/ 
			;		post²_xc	=		izª		-		ix²;
			;		rel²_c	= 		post²_xc	-		pre²_xc;
			;		hp²_o	=16+O[	ixH	]	-		oC;
			;		hp²_q	=	O[	ixΩ	]	-	O[	ixH	];
										CS² =16+	hp²_q + Oª[ inª ] -Oª[ ix² ];
			sv²		= newSVpvz(	0x6 |	CS²	);														dBUGsvCUR( sv², CS² );
			SvCUR_set(				sv²,	CS²	);	/*2026-09-24: differentiated xxDx CS² calc from xxCx	*/
			cube²  	= SvPVbyte_nolen(	sv²	);	p²  = cube² +16;

			;				enXhp=	post²_xc	| (		hp²_c<< 3 );
			if(		rel²_c ){
			    if( 	rel²_c< 0){		bs = ( -rel²_c )	<< 3;	hipa = *( (ui64*) cube ) >>bs;	}
			    else{					bs =   rel²_c	<< 3;	hipa = *( (ui64*) cube )<< bs;	}
			    switch(			enXhp ){	SwCASE_LPXOVER_10Y( hipa,					*( (ui64*)( K +ix² ) ),	*( (ui64*) cube² )  )  }
			}else{				/*	^lowpass crossover wye	^high passthrough, shifted	^low inclusion src		^wye output		*/
			    switch(			enXhp ){	SwCASE_LPXOVER_10Y( *( (ui64*) cube ),		 	*( (ui64*)( K +ix² ) ),	*( (ui64*) cube² )  )  }	
			    }					/*	^lowpass crossover wye	 ^high passthrough			^low inclusion src		^wye output		*/	

			;		post²_q	=	Oª[	inª	]	-	Oª[	ix²	];
			if(		post²_q )	{		iCEpACK( p², 	ix²,	izª,	inª,				cube²	);
							}	/*	^re-pack modified q-data vectors ix²..izª to cube²[ 16..16+post²_q-1 ]  	*/

			if(		hp²_q )	{		XLOAD(	p²,	hp²_o,	hp²_q,	cube,	cube²	);
							}	/*	^crossload (hp²_q) high-pass bytes from *(cube+O[ ixH ] ) to *p²			*/
			/* only after XLOAD:	*/	MOD_CUBE_Ω_AS_HIGHPASS();										ƒSUBΩ_E;

		/*	[iC+1]:	ƒsub NX4-xxCx: 	NEW CUBE² AS MODS											*/
		}else{							CS² = 16 +Oª[ ixΩ ] - Oª[ ix² ];									ƒSUB²_C;	dBUGsvCUR( sv², CS² );
			sv²		= newSVpvz(	0x6 |	CS²	);								
			SvCUR_set(				sv²,	CS²	);
			cube²  	= SvPVbyte_nolen(	sv²	);	p²  = cube² +16;

			;		switch( iz²-ix²){	SwCASE_LOWPASS_1I(							*( (ui64*)( K +ix² ) ), 	*( (ui64*) cube² )  )  }
								/*	^inline lowpass								^definitive src			^lowpass out		*/
			;		post²_q	=	Oª[	ixH	]	-	Oª[	ix²	];
			if(		post²_q )	{		iCEpACK( p², 	ix²,	iz², ixΩ,	 			cube²	);
							}	/*	^re-pack modified q-data vectors ix²..iz² to cube²[ 16..16+post²_q-1 ]  	*/
			if(	izª< ixΩ )		{		MOD_CUBE_Ω_AS_HIGHPASS();										ƒSUBΩ_E;
			}else	  		{		MOD_CUBE_Ω_AS_MODSxHPASS();									ƒSUBΩ_D;
			}				}																		*Edge( cube² ) = E[ iz² ];

		/*	[iC+X]:	ƒsub NXN-xxAxx:	NEW CUBEⁿ AS MODS 											*/	dBUG_NX4;
		if( endo_C){		
		  do	{		_ixⁿ = ixⁿ+7;			CSⁿ = 16 +Oª[ _ixⁿ ] - Oª[ ixⁿ ];									dBUGsvCUR( svⁿ, CSⁿ );
			svⁿ		= newSVpvz(	0x6 |	CSⁿ	);														
			SvCUR_set(				svⁿ,	CSⁿ	);
			cubeⁿ  	= SvPVbyte_nolen(	svⁿ	);	pⁿ  = cubeⁿ +16;											*Edge( cubeⁿ )= E[ izⁿ ];
									*( (ui64*) cubeⁿ ) = *( (ui64*)( K +ixⁿ ) ) &0x00FFFFFFFFFFFFFF;
								/*	^inline lowpass (we're just gonna hardcode this one since it's constant)	*/
					postⁿ_q	=		Oª[ _ixⁿ ] - Oª[	ixⁿ	];
			if(		postⁿ_q )	{		iCEpACK( pⁿ,	ixⁿ, izⁿ, _ixⁿ, cubeⁿ );
							}	/*	^re-pack modified q-data vectors ixⁿ..izⁿ to cubeⁿ[ 16..16+postⁿ_q-1 ]  	*/
			ixⁿ+=7;	izⁿ+=7;
			cubeⁿ[	CSⁿ	] = 0;		AvPOST( iCª, svⁿ );
			} while( --endo_C );
			}

		cube²[		CS²	] = 0;		AvPOST( iCª, sv² );													
																}/*



*/
	else	{	cS = 	sprintf(	aString,		lightning );
			cS +=	sprintf(	aString +cS,	"\n	%s: ( tc\xA6: %d) overruns vector map!  Cannot commit changes!\n\n", __FUNCTION__, tcª );
			AvDBUG_PUSH(	aString, cS );
			return;
		}
//	if( izΩ -ixº <1 ||trace){ trace=1;	printf( "\r	%s() exit, but first, AvCUT_B4( %lld, %lld )...	%s line %d\n", __FUNCTION__, iC, iCx, __FILE__, __LINE__ ); }
																			AvCUT_B4( iC,	iCx );		dBUGmx( izΩ+4, ix¹, iz¹ );

//	if( iSV >=251 )	{	dBUG_3A("\n!	_av_commit() at iSV:%d	%s line %d\n", iSV, __FILE__, __LINE__);
//				_av_commit();	
//				INIT_AvCOMMIT;
//				}
#ifdef		_sv_commit_nx_EaCX_VER
	#include	"EaCx_undef_alias.h"
	}
#else
	}
	#define	_sv_commit_nx_EaCX_VER
	#include "_sv_commit_nx.c"
#endif



/* **	***	***	MEXICAN FIESTA	***	***/