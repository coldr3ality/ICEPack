#include <stddef.h>
#include <stdbool.h>
#include <stdio.h>
#include <math.h>

#include "EXTERN.h"
#include "perl.h"
#include "XSUB.h"

#include "dBUG.h"
#include "_xalloc.h"
//#define RT		printf("\n	return %llX; 		%d	+%d +1			%s	line %d\n", x, vx0 & 0x7F, _0,		__FILE__, __LINE__ );
//#define	dBUG_ABLATE
#ifdef	dBUG_ABLATE
	#define dBUGAbEOD		printf("\n!	ablative region extends past end of last cube, #%lld\n", iC );
	#define dBUGabSTART		printf("\n!	ablative region starts at vector v: %d\n", v );
	#define dBUGabEXT0		printf("\n!	ablative region extends past cube #%lld boundary\n", iCº );
	#define dBUGabEXT1		printf("\n!	ablative region extends past cube #%lld+1 boundary: searching...\n", iCº );
	#define dBUGabEiC0		printf("\n!	ablative region ends in cube #%lld\n",	iC );
	#define dBUGabEiC1		printf("\n!	ablative region ends in cube #%lld+1\n", iCº );
	#define dBUGab_zzC		printf("\n!	there is more than one more cube; \n", iCº );
	#define dBUGab_zC		printf("\n!	cube #%lld is the last cube; switching to epilocal context...\n", iCº );
	#define dBUGab			printf("\n...	tossing %lld.%d: %llX..%llX\n", iC, ic, E[v]-B[v], E[v]-1);
#else
	#define dBUGAbEOD
	#define dBUGabSTART
	#define dBUGabEXT0
	#define dBUGabEXT1
	#define dBUGabEiC0
	#define dBUGabEiC1
	#define dBUGab_zzC
	#define dBUGab_zC
	#define dBUGab
#endif

ui64 vx0, vx;	//temp, alpha debugging


ui64 _xalloc_ea( ui64 _0,	struct EaCx *ea ){		/* <temp> */	vx0=0; vx=0; 	ui64 iCº;	char icº;	/* </temp>	*/
    ui64	x, Zu, Zv, Zzv;
    switch( ea->loc ){
	case 0:
	_start:			zzC=(	zC =	AvFILLp(	avICE ) )-1;
			INIT_MxRACK(64);		lo =0;	hi =	nC=zC+1;				/*	Aº = AvARRAY( avICE );	*/
			INIT_AvCOMMIT;				cube	=	SvPVbyte_nolen(	*	Aº );
			if( zC==-1){ 		x = _0|ea->º;		E[ 0 ]	=	(	A[ 0 ]=x	)+(	B[ 0 ]=1	);	RW[ 0 ]=new;	ea->loc=2;	RT return x;	}
			if(			ea->º	> *Edge(	cube	) ){							iC= hi>>1;			ea->loc=3;	goto	_search;
			}else if(		ea->º	!=*Edge(	cube	) ){									PRIMOLOC;	ea->loc=3;	goto	_loca;
			}else if( zC ){ zcΩ =zcOf( ( cubeΩ=	cube ) ); CSΩ=	SvCUR(	svΩ = 	*	Aº );	iC=0;	ANTELOC;	ea->loc=1;
/*	_inter:	*/							cube	=	SvPVbyte_nolen( sv= *(	Aº+	iC+1 ) );	INTERLOCea;				goto	_inter;
			}else				{Op3;	  			 								PRIMOLOC;	ea->loc=2;	goto	_epiloc;
								}

	case 1:	if(			ea->º	!= *Edge(	cubeΩ	) ){							++iC;	ReICEΩz; 	ea->loc=3;	goto	_next_x;	}
			if(	iC != zC )	{	/*	Op#		E []				A []			B []				RW []	O/I []		L []	*/
	_inter:		if( _0 ){		 /*	op is not interlocal if  value  >1	*/				++iC;				ea->loc=3;	goto	_intra_uv; }
						Zv = E[ 0 ]-B[ 0 ];
				if(		Zv >ea->ⁿ ){	/* vector x INIT	*/		
				    if(		A[0] >1 )	{OpV0	++	*Edge( cubeΩ );  --	A[ 0 ];	   ++	B[ 255 ];		ReICEΩz;
/*			*/	    }else if( A[0]==1 )	{							A[ 0 ]=A[255];	B[ 0 ]+=B[255]+1;				
/*	!|+=		*/		if(	zcΩ<1)	{OpV1;	 											AvCUT1B4( iC );	
/*	=|+=	*/		}else		{OpV2;		*Edge( cubeΩ ) -=	A[ 255 ]	+	B[ 255 ];		cubeΩ[		O[255] ]=0;	dBUGsvCUR( svΩ, O[255] );
/*			*/				/* delete end cyclum */		SvCUR_set( svΩ, O[255] );			cubeΩ[		zcΩ-- ]=0;
/*			*/					}
/*	=|==	*/	    }else/*	A[0]==0*/{OpVn;	/* Abnormal encoding: null padding at non-origin.  Non-fatal and self-healing.	*/
/*			*/			++	hit;	}																ea->loc=1;	RT return ea->º;	//x=ea->º;
				}else if(	Zv<	ea->ⁿ){	/* vector x ADD		*/	deIce_vKEI(	0, 1	);	u=0;	v=1;
/*	=>|_	*/	    if(		A[1] >1 )	{OpV3;	  ++	E[ 0 ];		  ++	A[ 0 ];	 /*INTERLOCea sets:	RW[0]=mod;	*/
														   --	A[ 1 ];						RW[1]=mod;
/*	=>|=	*/	    }else			{OpV4;		E[ 0 ] =E[ 1 ];	  ++	A[ 0 ];						RW[1]=null; O[1]=O[2];	L[1]=L[2];
					--	xcª;								if(	A[1]==1	)	B[0]+=B[1];
														else				B[0]+=B[1]-1;
								}									/*alpha:*/++iC;				ea->loc=3;	RT return E[0]-B[0];
/*	__>!		*/	}else			{OpVmax; 													ASSUME_LOC( 1 );	RT return ea->ⁿ;
								}
			}else				{Op3;	cubeΩ	=	SvPVbyte_nolen(	   *(	Aº+	iC++ ) );
	_epiloc:											MxINIT;							INTERLOC_NX;
								while( ic< zc ){			DeICE_vEI(	u, v	);	u=v++; }		MkIn;		Oª[ u ] =O [ u ];
																								Oª[ v ] =O [ u ] +L[ u ];
			/* fallthrough 	*/		}														uMOD;	ea->loc=2;
	case 2:					x = _0|ea->º;								EPI_EA( x );					RT			RT return x;
	case 3:	/* continuing intraloc.		*/
	_next_x:	if(				ea->º< *Edge(	cube ) ){		/*	cube¹ is a lookahead for cube	*/	
			    if(			iC< zzC)	{		cube¹	=	SvPVbyte_nolen(	*(	Aº+ 	iC+1 ) );
/*	search	*/	if(			x >	*Edge(	cube¹ ) )	{	/*	commit & search		*/		SvCOMMIT;
														lo =iC+2;	hi =nC;		iC= ( lo+hi )>>1;
	_search:		    do{					cube	=	SvPVbyte_nolen( (sv=*(	Aº+	iC ) ) );
					if(	ea->º== *Edge(	cube	) ){//	zcΩ = zcOf( cube );
					    if( iC != zC )	{					zcΩ = zcOf( cube );
								cubeΩ =	cube; CSΩ =	SvCUR(	svΩ =sv ); zcΩ =zcOf( cube );	ANTELOC;	ea->loc=1;		/*	_inter:	*/
										cube	=	SvPVbyte_nolen( sv= *(	Aº+	iC+1 ) );	INTERLOCea				goto	_inter;
					    }else		{Op3;	cubeΩ	=	SvPVbyte_nolen(	   *(	Aº+	iC-1 ) );							goto	_epiloc;
								}
					}else if( ea->º< *Edge(	cube	) ){	iC=(( hi	= iC )+lo	)>>1;  if(	iC==hi ){	INTRaLOC; 				goto	_loca; 	}
					}else{/*	ea->º >*Edge(	cube)	*/	iC=(( lo	= iC )+hi	)>>1;  if(	iC==lo ){	INTRaLOC1Up;				/*	_loca:	*/
	_loca:				ocª= oc= ixº= 0;	bal_iC=0;		MxINIT;
						xcª=	xc=zc= zcOf(	cube	);	DeICE0_uE(	0, 1	);	u=0;	v=1;					I[ 0 ]=0;
						while( ea->º >E[ u ] ){			DeICE_vEI(	u, v	);	u=	v++; 	}						goto	_intra;
						} }
	/* search		*/	} while( 1 );					}
				}else if(		iC != zC ){	cube¹	=	SvPVbyte_nolen(	*(	Aº+	iC+1 ) );
	/* co-epiloc	*/	if(	ea->º >=	*Edge(	cube¹ ) )	{	CoANTELOC();		ReINTERLOC¹;  	RUN_iC;					goto	_co_epi;	}
				}else	{															
	_co_epi:					x = _0|ea->º;				CoEPILOC();		EPI_EA( x );			uMOD	ea->loc=2;	RT return x;
						}
						xcª_SOFT_RESET(224);			CoANTELOC();		ReINTERLOC¹;
				if(		ea->º != E[ u ] )	{											RUN_iC;
					if(	ea->º != *Edge(	cube¹ ) )	{/*	CoINTRaLOC(x)	*/	
					}else	/* x on 2nd edge	*/	{	CoANTELOC();		ReINTERLOC;		TRACK_iC;
													DeICE0_vKEI(u,v);										/*	goto	_intra;	*/
												}
				}else		/* x on 1st edge	*/	{									TRACK_iC;
													DeICE0_vKEI(u,v);										/*	goto	_intra;	*/
				}								}	CoINTRaLOC( ea->º );									/*	goto	_intra;	*/
	/*		LOCAL GEOMETRY DETERMINES RARE EDGE CASE THAT DECREMENTS SEEK POSITION (u, v)				*/
	/*		In a rare case, the target vector field must be encoded within the same compression run as the field before it, if:
				> target vector field is uninitialized.
				> the initial increment is 0  ( _0==0).
				> the preceding vector field is adjacent, and its value is maxed out.

			The cheapest test is (_0==0), so we'll do that first; we must calculate E[ u ] and Zu to rule out the others.			*/
	_intra:{
		if( _0){					/* vector fields part;	cancel edge case */	
			if(		E[ u ]== ea->º ){					deIce_vKEI(	u, v	);	u=v++;	}
				Zu=	E[ u ]-B[ u ];
		}else if(		E[ u ]!= ea->º ){/* adjacent not max;	cancel edge case */
	_intra_uv:  	Zu=	E[ u ]-B[ u ];	
		}else{										deIce_vKEI(	u, v	);
				Zu=	E[ v ]-B[ v ];
			if(	Zu<= ea->ⁿ ){		/* already initialized;	cancel edge case */	u=v++;
			/*						Op#	E []				A []			B []				RW []	O/I []		L []	*/
/*	=+_=  */	}else if(		 A[ v ] >1)	{OpT  ++	E[ u ];		  --	A[ v ];	  ++	B[ u ];			vMOD;	ea->loc=3;	RT return ea->º;	//x=ea->º;
/*	=+==  */	}else					{OpT0	E[ u ] =E[ v ];	  ++	A[ u ];						vNUL;	O[v]=O[v+1];	L[v]=L[v+1];
					--	xcª;								if(	A[v]==1	)	B[u]+=B[v];
														else				B[u]+=B[v]-1;				ea->loc=3;	RT return ea->º;	//x=ea->º;
									}													uMOD;
			}
		if(		Zu >ea->ⁿ ){	x =	ea->º+_0;	vx0=ea->º;	if( x >ea->ⁿ ){	 x=ea->ⁿ;		/*_0=( ea->ⁿ -(Zu-A[ u ] ) )-1;*/ }
						vx=	x;
		long long int		d = Zu -x;	/*	inclusion operation to initialize vector field ea->º..ea->ⁿ with value _0					*/
/*		vector x does not exist			Op#	E []				A []			B []				RW []	O/I []		L []	*/
/*	_+_		*/	if(		d >1	){		OpV6;	E[ v ]=E[ u ];		A[ v ] = d -1;	B[ v ] = B[ u ];		vNEW;	O[ v+1 ]=O[ v ];
/*			*/		 ++	xcª;					E[ u ]=x+1;		A[ u ] -= d;	B[ u ] = 1;		uMOD;	O[ v ]=O[ u ];	I[ v ] = I[ u ];	L[ v ]=0;
/*	_+=		*/	}else if(	d==1 ){		OpV7;				    --	A[ u ];	   ++	B[ u ];			uMOD;					
/*	===		*/	}else{ ++	hit;			OpV8;
/*			*/		}																						RT return x;
		}else if(	Zu==ea->ⁿ )			{OpVmax;											ASSUME_LOC( 3 );		RT return ea->ⁿ;	//x=ea->ⁿ;
									}

/* vector field x00..x0F DOES capture an existing key/value serialization for x .	*/
									ui64		_1,				_1t;
		if( ea->º<=	Zu )	{	/*	99.99%:	Zu is the current value of vector field ea->º..ea->ⁿ		*/
			vx0=Zu;		if( Zu	+_0< ea->ⁿ )	{ _1=			_1t= _0+1;			x = Zu +_1;		}
						else					{ _1= ea->ⁿ-Zu;	_1t= ea->ⁿ -(Zu -A[ u ]);	x = ea->ⁿ;		}
		}else{			/*	0.01%:	ea->º intersects Zu..E[ u ]-1; current value is 0			*/
			vx0=ea->º;	if( ea->º	+_0< ea->ⁿ )	{ _1=			_1t= _0+1;			x = ea->º+_1;		}
						else					{ _1=0x7F; 		_1t= ea->ⁿ -(Zu -A[ u ]);	x = ea->ⁿ;		}
			}vx=x;

		if(			E[ u ]<=	x ){	/* step v req'd for this operation */
		    if( RW[ v ] == null )  	{	if(		ic != zc )	{									deIce_vKEI( u, v );	//dBUG_5A("\r step v acquired w/o roll (%lld.%d) E[v: %d]=%llX	line %d\n", iC, ic, v, E[v], __LINE__);
								}else if(	iC != zC )	{			ReINTERLOC;  TRACK_iC;	DeICE0_vKEI(u,v);	//dBUG_5A("\r step v acquired w/ roll  (%lld.%d) E[v: %d]=%llX	line %d\n", iC, ic, v, E[v], __LINE__);
								}else			{												goto	_de_epiloc;
							}					}//else												dBUG_5A("\r step v already had (%lld.%d) E[v: %d]=%llX 	 line %d\n", iC, ic, v, E[v], __LINE__);
		    if(  		E[ v ] >	x ){	/*	normal serialized key-value structure: only one ic in vector field ea->º..x			*/
	//		dBUG_0A( "\n!!\n!!\n!!	NO ABLASION NECESSARY\n!!\n!!\n!!");
/*!*/	    }else{	iCº=iC;	icº=ic;	/*	shit!  there's an ablative region, starting with vector [v]						*/			dBUGabSTART	
/*!*/		if(				x <	*Edge(	cube ) ){	/*	ablative region is entirely contained within cube #iC			*/
/*!*/		}else{	bal_iC=1;						/*	er.. tell SvCOMMIT to truncate cube #iC:		*/	CS = 16+O[ u ]-oCS;	dBUGabEXT0
/*!*/		    if(				iC< zzC )	{	cube¹	=	SvPVbyte_nolen(		*(1+	iC +Aº ) );									dBUGab_zzC
/*!*/			if(			x >=	*Edge(	cube¹ ) ){		ui64	_lo =iC+1, _hi =nC;		iC= ( _lo+_hi )>>1;							dBUGabEXT1		
/*!*/_v_search:	    do {					cube	=	SvPVbyte_nolen(	sv =*(	iC +Aº ) );
/*!*/				if(		x >	*Edge(	cube ) )	{	iC =( ( _lo = iC )+_hi )>>1;	if(	iC !=_lo )				continue;
/*!*/											if(	iC !=zC ){	ReINTERLOC;				}else		goto	_de_epiloc;
/*!*/				}else if(	x !=	*Edge(	cube ) )	{	iC =( ( _hi = iC )+_lo )>>1;	if(	iC !=_hi )				continue;
/*!*/														ReANTELOC;
/*!*/				}else						{if(	iC !=zC ){	ReINTERLOC;				}else		goto	_de_epiloc;
												}
/*!*/ break;			} while( 1 );
/*!*/			}else							{			ReINTERLOC¹;			}
/*!*/		    }else								{if(	iC !=zC ){	ReINTERLOC;				}else		goto	_de_epiloc;
/*!*/											}
/*!*/		    if(   	iC ==zC && x >= *Edge(	cube ) ){							TRACK_iC;
/*!*/_de_epiloc:		;	xcª =u;											if( ixM==0xFF)	{	MkIn;	Oª[ u ] =O [ u ];	}
/*!*/				;	xc= I[ u ];											if(	iCº!=iC )					CS	-=	L[ u ];
/*!*/				if(ea->º<= Zu )	{	OpVEu	E[ u ]=x+1;		A[ u ]+=x-Zu;	B[ u ]=1;			uEPI
/*!*/				}else		{	OpVEv	E[ u ]=ea->º;					B[ u ]=ea->º-Zu;	uMOD
/*!*/				++	xcª;					E[ v ]=x+1;		A[ v ]=_1;		B[ v ]=1;			vEPI		I[ v ]=xc;
															ReICEuOx(	u, v ); 	u=v++;
/*!*/				;			}/*	Op#	E []				A []			B []				RW []	O/I []		L []	*/
/*!*/				;																	ea->loc=2;	RT return x;
/*!*/				}
/*!*/		    ;			xc =	I[ xcª =v ];		E[ v ] = *Edge(	cubeΩ );			TRACK_iC;
/*!*/		    }/*		^ inform TRACK_iC that it should not map the part of cube iCº to be truncated	*/
/*!*/_ablate:	if( x >= *Edge( cube ) || x< *Edge(cubeΩ) ){	printf( lightning ); printf( "\n!	the _v_search block didn't get us in the right cube...\n");}
/*!*/		do{dBUGab --	xcª;		deICE_v(	cube[ ++ic ], v );					
/*!*/ 				E[ v ]+=		A[ v ]  +	B[ v ];		//	O[v]+=L[v];
/*!*/		    }while(	E[ v ]<=	x );	K[ v ] =	cube[ ic ];
/*!*/																		//	CS=pq -cube;
/*!*/		O[v+1]	= oCS+(pq -cube)-16;	I[ v ]= oc+ ic;		O[ v ] = O[ v+1 ]-L[ v ];
//			dBUG_7A("%s: %3lld.%d..%lld.%-3d ablated	%s line %d\n", __FUNCTION__, iCº, icº, iC, ic-1, __FILE__, __LINE__ );
/*!*/		}

	_op_v:	;					Zzv	=	E[ v ]-B[ v ]-1;
			if(		ea->º<= Zu )	{/*	x = Zu +	_1;		99.99%:	Zu is the current value of vector field ea->º..ea->ⁿ		*/	
/*		encoding unit u swept 			Op#	E []				A []			B []				RW []	O/I []		L []	*/
															A[ u ]+=_1;					uMOD
/*	_>_==	*/	if(			x <	Zzv)	{OpV_uv	E[ u ]=x+1;		A[ v ]=Zzv-x;	B[ u ]=1;			vMOD
			//		if(A[v] >500 ){		printf("\n (Zzv: %lld) = (E[v: %d]: %lld) - (B[v]: %d)-1;\n", Zzv, v, E[v], B[v] );
			//						printf("\n (A[v]: %d) = (Zzv-(x: %lld) ) ==%lld\n", A[v], x, Zzv-x );
			//			}
/*	_-_-=  	*/	}else if(		x !=	Zzv)	{OpV_u	E[ u ]=E[ v ];	/*	A[ v ]=0;	*/	B[ u ]=E[ v ]-x;		vNUL	O[v]=O[v+1];	L[v]=L[v+1];
					  --	xcª;			
/*	_-_==  	*/	}else				{OpV_u1	E[ u ]=E[ v ];	/*	A[ v ]=0;	*/	B[ u ]=B[ v ]+1;	vNUL	O[v]=O[v+1];	L[v]=L[v+1];
					  --	xcª;			}
			}else				{/*	x = ea->º+	_1;		0.01%:	ea->º originates in Zu..E[ u ]-1; current value is 0		*/
/*		encoding unit u splits 			Op#	E []				A []			B []				RW []	O/I []		L []	*/
											E[ u ]=ea->º;					B[ u ]=ea->º-Zu;	uvMOD
/*	_=-_+_=	*/	if(			x <	Zzv)	{OpVuvw	w=v+1;
											E[ w ]=E[ v ];		A[ w ]=Zzv-x;	B[ w ]=B[ v ];		wNEW	O[w+1]=O[ w ];
					++	xcª;					E[ v ]=x+1;		A[ v ]=_1;		B[ v ]=1;					O[ w ]=O[ v ];	I[ w ] = I[ v ];	L[ w ]=0;
					if( ixM == 0xFF){	MkIn;			reIce_uO(	u, v );	}					/*	O[w+1]=O[ w ]=O[ v ];	questionable	*/
					else{							reIce_uOx(	u, v );	}u=v++;					//RT	ea->loc=3;	RT return;

/*	_=-_-=  	*/	}else if(		x!=	Zzv)	{OpVuv/* E[ v ]=E[ v ]	*/	A[ v ]=_1;		B[ v ]=E[ v ]-x;
/*	_=-_==  	*/	}else				{OpVuv1/*E[ v ]=E[ v ]	*/	A[ v ]=_1;  	B[ v ]+=1;
								}	}
		}else	{/*			x >=	E[ u ]:	* step v NOT req'd */								uMOD
/*	_-==    	*/   	if( ea->º<= Zu )		{OpV_t/*	E[ u ]=E[ u ]	*/	A[ u ]+=_1;	B[ u ]-=_1;		
/*	_=-=   	*/	}else 				{OpVv	E[ v ]=E[ u ];		A[ v ]=_1;		B[ v ]=E[ u ]-x;		vNEW	O[ v+1	]=O[ v ];	
					++	xcª;					E[ u ]=ea->º;	/*	A[ u ]+=0	*/	B[ u ]=ea->º-Zu;			O[ v		]=O[ u ];	I[ v ] = I[ u ];	L[ v ]=0;
				}					}														//	RT	ea->loc=3;	RT return;
		}																					RT return x;
	default:	printf("\n!%s:	invalid context: %d\n", __FUNCTION__, ea->loc );								RT return x;
	    }
	}

void	_xalloc0x7_all(){														dBUGavCLR	dBUGinit_mx
	ui64 x, y, _0;
	struct EaCx ea={ .loc= 0 };

	za =	AvFILLp(	avArg);								if( za ==-1)	/*	no args */		return;
	for( a=0; a<= za; ++a ){			x =	ARG( a );
						ea.º	=	x &	0xFFFFFFFFFFFFFF80;
						ea.ⁿ	=	x |	0x000000000000007F;
					_0		=	x &	0x000000000000007F;
		y=_xalloc_ea(	_0,	&ea );
		}_ctx_commit(	&ea );
	}

ui64	_xalloc0x7F_1x( ui64	x ){ /* expects global (unsigned long long int) x			*/		dBUGavCLR	dBUGinit_mx
	struct EaCx ea={	.loc	= 0,
					.º	=	x &	0xFFFFFFFFFFFFFF80,
					.ⁿ	=	x |	0x000000000000007F	};
	ui64	y,		_0		=	x &	0x000000000000007F;
	y=_xalloc_ea(	_0,	&ea );
	_ctx_commit(		&ea );
	return y;
	}

ui64	_xalloc0x7_1x(  ui64	x ){ /* expects global (unsigned long long int) x			*/		dBUGavCLR	dBUGinit_mx
	struct EaCx ea={	.loc	= 0,
					.º	=	x &	0xFFFFFFFFFFFFFFF8,
					.ⁿ	=	x |	0x0000000000000007	};
	ui64	y,		_0		=	x &	0x0000000000000007;
	y=_xalloc_ea(	_0,	&ea );
	_ctx_commit(		&ea );
	return y;
	}

void	_xalloc0x7F_all(){														dBUGavCLR	dBUGinit_mx
	//	This "_all()" implementation is temporary, quick and dirty, just to test the "_ea()" iterator interface.
	//	It makes no sense to expect a pre-populated array for use in an iterator context
	ui64 x, y, _0;
	struct EaCx ea={ .loc= 0 };

	za =	AvFILLp(	avArg);								if( za ==-1)	/*	no args */		return;
	for( a=0; a<= za; ++a ){			x =	ARG( a );
						ea.º	=	x &	0xFFFFFFFFFFFFFF80;
						ea.ⁿ	=	x |	0x000000000000007F;
					_0		=	x &	0x000000000000007F;
		y=_xalloc_ea(	_0,	&ea );		printf("\n\t\t\t\t\n\t\t\t\t\n\t\t\t\t\n\t\t\t\t\n\t\t\t\t\n%s\nx:	0x%llX( %lld) = 0x%llX+%d;	\n%llX+%d = %llX ..%llX	ea.loc: %d) );\n",
																		__FUNCTION__,	x,		x,	ea.º, ea.ª+1, 	vx0,	ea.ª+1,	vx, ea.ⁿ,	ea.loc	);
		}_ctx_commit(	&ea );
	}

		/*	The "_ablate" loop discards extraneous ICE datums beyond the first one in vector field ea->º..ea->ⁿ— only the 1st is significant.
			These would be abnormal for ICEPack's serialized vector fields, but this function could be applied more broadly.

				>	While it's not a critical concern from a computational complexity standpoint within the intended application,
					it would be more efficient to shift the extraneous region than clear it, as this causes work for _sv_commit_1x().
				>	The shift approach would preserve some evidence in case the extra data actually is erroneous.
				>	The shift approach would require a lot more engineering than this simple one-liner.		*/


/*	you are alive.	*/
/*	I am alive.	*/
//	............,.,............,,,,............