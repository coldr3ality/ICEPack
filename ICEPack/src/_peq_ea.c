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
#include <stddef.h>
#include <stdbool.h>
#include <stdio.h>
#include <math.h>

#include "EXTERN.h"
#include "perl.h"
#include "XSUB.h"

#include "dBUG.h"
#include "_peq.h"
//#define RT		printf("\n	return %llX; 		%d	+%d +1			%s	line %d\n", x, vx0 & 0x7F, _0,		__FILE__, __LINE__ );

ui64 vx0, vx;	//temp, alpha debugging


ui64 _peq_ea( struct EaCx¹ *ea, ui64 _0, ui64 x00, ui64 x07 ){		/* <temp> */	vx0=0; vx=0; 	ui64 iCº;	char icº;	/* </temp>	*/
    #include "EaCx_def_alias.h"

    ui64	x, Zu, Zv, Zzv;//	char xc;
    switch( ea->loc ){
	case 0:	/* state 0, "_exo" isn't used by inclusionary methods.		*/
	case 1:																Aº = AvARRAY( avICE );
	_start:			zzC=(	zC =	AvFILLp(	avICE ) )-1;
			MxINIT¹;			lo =0;	hi =	nC=zC+1;
			INIT_AvCOMMIT;				cube	=	SvPVbyte_nolen(	*	Aº );
			if( zC==-1){ 		x = x00|_0;		E[ uº]	=	(	A[ uº]=x	)+(	B[ uº]=1	);	RW[ uº]=new;	ea->loc=epi;	return x;	}
			if(				x00	> *Edge(	cube	) ){							iC= hi>>1;			ea->loc=intra;	goto	_search;
			}else if(			x00	!=*Edge(	cube	) ){									PRIMOLOC;	ea->loc=intra;	goto	_loca;
			}else if( zC ){ zcΩ =zcOf( ( cubeΩ=	cube ) ); CSΩ=	SvCUR(	svΩ = 	*	Aº );	iC=0;	ANTELOC¹(tº);	ea->loc=inter;
/*	_inter:	*/							cube	=	SvPVbyte_nolen( sv= *(	Aº+	iC+1 ) );	INTERLOCea(uº, vº);		goto	_inter;
			}else				{Op3;	  			 								PRIMOLOC;	ea->loc=epi;	goto	_epiloc;
								}

	case 2:	if(			x00	!= *Edge(		cubeΩ	) ){							++iC;	ReICEΩz; 	ea->loc=intra;	goto	_next_x;	}
			if(	iC != zC )	{	/*	Op#		E []				A []			B []				RW []	O/I []		L []	*/
	_inter:		if( _0 ){		 /*	op is not interlocal if  value  >1	*/				++iC;				ea->loc=intra;	goto	_intra_uv; }
						Zv = E[ uº]-B[ uº];
				if(		Zv >x07 ){	/* vector x INIT	*/		
				    if(		A[uº] >1 )	{OpV0	++	*Edge( cubeΩ );  --	A[ uº];	   ++	B[ tº];		ReICEΩz;
/*			*/	    }else if( A[uº]==1 ){							A[ uº]=A[ tº];	B[ uº]+=B[ tº]+1;				
/*	!|+=		*/		if(	zcΩ<1)	{OpV1;	 											AvCUT1B4( iC );	
/*	=|+=	*/		}else		{OpV2;		*Edge( cubeΩ ) -=	A[ tº]	+	B[ tº];		cubeΩ[		O[ tº] ]=0;	dBUGsvCUR( svΩ, O[ tº] );
/*			*/				/* delete end cyclum */		SvCUR_set( svΩ, O[ tº] );			cubeΩ[		zcΩ-- ]=0;
/*			*/					}
/*	=|==	*/	    }else/*A[uº]==0*/{OpVn;	/* Abnormal encoding: null padding at non-origin.  Non-fatal and self-healing.	*/
/*			*/			++	hit;	}																ea->loc=inter;	RT return x00;
				}else if(	Zv<	x07){					DeICE_vKEI(	uº, vº );	
/*	=>|_	*/	    if(		A[ vº] >1)	{OpV3;	  ++	E[ uº];		  ++	A[ uº];	 /*INTERLOCea sets:	RW[ uº]=mod;	*/
														   --	A[ vº];						RW[ vº]=mod;
/*	=>|=	*/	    }else			{OpV4;		E[ uº] =E[ vº];	  ++	A[ uº];						RW[ vº]=null; O[ vº]=O[wº];	L[ vº]=L[ wº];
					--	izΩ;								if(	A[ vº]==1	)	B[ uº]+=B[ vº];
														else				B[ uº]+=B[ vº]-1;
								}									/*alpha:*/++iC;				ea->loc=intra;	RT return E[ uº]-B[ uº];
/*	__>!		*/	}else			{OpVmax; 												ASSUME_LOC( inter );	RT return x07;
								}
			}else				{Op3;	cubeΩ	=	SvPVbyte_nolen(	   *(	Aº+	iC++ ) );
	_epiloc:											MxRESET¹;						INTERLOC_NX¹(uº, vº);
								while( ic< zc ){			DeICE_vEI(	u, v	);	u=v++; }		MkIn;		Oª[ u ] =O [ u ];
																								Oª[ v ] =O [ u ] +L[ u ];
			/* fallthrough 	*/		}														uMOD;	ea->loc=epi;
	case 3:					x = x00|_0;								EPI_EA¹( x );					RT			RT return x;
	case 4:	/* continuing intraloc.		*/
	_next_x:	if(				x00< *Edge(	cube ) ){		/*	cube¹ is a lookahead for cube	*/	
			    if(			iC< zzC)	{		cube¹	=	SvPVbyte_nolen(	*(	Aº+ 	iC+1 ) );
/*	search	*/	if(			x >	*Edge(	cube¹ ) )	{	/*	commit & search		*/		SvCOMMIT¹( ea );
														lo =iC+2;	hi =nC;		iC= ( lo+hi )>>1;
	_search:		    do{					cube	=	SvPVbyte_nolen( (sv=*(	Aº+	iC ) ) );
					if(		x00== *Edge(	cube	) ){//	zcΩ = zcOf( cube );
					    if( iC != zC )	{					zcΩ = zcOf( cube );
								cubeΩ =	cube; CSΩ =	SvCUR(	svΩ =sv ); zcΩ =zcOf( cube );	ANTELOC(tº);	ea->loc=inter;		/*	_inter:	*/
										cube	=	SvPVbyte_nolen( sv= *(	Aº+	iC+1 ) );	INTERLOCea(uº, vº);		goto	_inter;
					    }else		{Op3;	cubeΩ	=	SvPVbyte_nolen(	   *(	Aº+	iC-1 ) );							goto	_epiloc;
								}
					}else if(	x00< *Edge(	cube	) ){	iC=(( hi	= iC )+lo	)>>1;  if(	iC==hi ){	INTRaLOC; 				goto	_loca; 	}
					}else{/*	x00 >*Edge(	cube)	*/	iC=(( lo	= iC )+hi	)>>1;  if(	iC==lo ){	INTRaLOC1Up;				/*	_loca:	*/
	_loca:					oc= ixº= 0;	bal_iC=0;		MxRESET¹;			u=uº; v=vº;
						izΩ = zc = zcOf(	cube	);	DeICE0_uE(	u, v	);							I[ u ]=0;
						while( x00 >E[ u ] ){				DeICE_vEI(	u, v	);	u=	v++; 	}						goto	_intra;
						} }
	/* search		*/	} while( 1 );					}
				}else if(		iC != zC ){	cube¹	=	SvPVbyte_nolen(	*(	Aº+	iC+1 ) );
	/* co-epiloc	*/	if(		x00 >= *Edge(	cube¹ ) )	{	CoANTELOC();		ReINTERLOC¹;  	RUN_iC;					goto	_co_epi;	}
				}else	{															
	_co_epi:					x = x00|_0;				CoEPILOC();		EPI_EA¹( x );			uMOD	ea->loc=epi;	RT return x;
						}
						izΩ_SOFT_RESET(224);			CoANTELOC();		ReINTERLOC¹;
				if(			x00 != E[ u ] )	{											RUN_iC;
					if(		x00 != *Edge(	cube¹ ) )	{/*	CoINTRaLOC(x)	*/	
					}else	/* x on 2nd edge	*/	{	CoANTELOC();		ReINTERLOC;		TRACK_iC;
													DeICE0_vKEI(u,v);										/*	goto	_intra;	*/
												}
				}else		/* x on 1st edge	*/	{									TRACK_iC;
													DeICE0_vKEI(u,v);										/*	goto	_intra;	*/
				}								}	CoINTRaLOC( x00 );									/*	goto	_intra;	*/
	/*	LOCAL GEOMETRY DETERMINES RARE EDGE CASE FOR WHICH THE SEEK LOOP MIGHT BREAK ONE STEP EARLY	*/
	/*	Occasionally the target prefix field must be encoded within the same compression run as the field before it, if:
			> target prefix field is uninitialized.
			> the initial increment is 1  (when  _0==0, as it is "zero based").
			> the preceding key is in a regular series with the target key, and its value is maxed out.

		I.E., a max value under one key can adjoin in compression with a min value under the next key in a regular series,
		as keys are sorted and key/value pairs are serialized and compressed together in one flat stream.					*/
	_intra:{
		if( _0){						/* no adjoinment—	if target key requires initialization, initial value will be non-zero  	*/	
			if(		E[ u ] ==	x00 ){					DeICE_vKEI(	u, v	);			u=v++;	}
				Zu=	E[ u ]-B[ u ];
		}else if(		E[ u ] !=	x00 ){	/* no adjoinment—	preceding key not in series and/or value not max	 */
	_intra_uv:  	Zu=	E[ u ]-B[ u ];	
		}else{										DeICE_vKEI(	u, v	);
				Zu=	E[ v ]-B[ v ];
			if(	Zu<= x07 ){			/* no adjoinment—	target key already initialized and zero-increment is illegal	*/	u=v++;
			/*						Op#	E []				A []			B []				RW []	O/I []		L []	*/
/*	=+_=  */	}else if(		 A[ v ] >1)	{OpT  ++	E[ u ];		  --	A[ v ];	  ++	B[ u ];			vMOD;	ea->loc=intra;	RT return x00;
/*	=+==  */	}else					{OpT0	E[ u ] =E[ v ];	  ++	A[ u ];						vNUL;	O[v]=O[v+1];	L[v]=L[v+1];
					--	izΩ;								if(	A[v]==1	)	B[u]+=B[v];
														else				B[u]+=B[v]-1;				ea->loc=intra;	RT return x00;
									}													uMOD;
			}
		if(		Zu >x07 ){	x =	x00+_0;	vx0=x00;	if( x >x07 ){	 x=x07;		/*_0=( x07 -(Zu-A[ u ] ) )-1;*/ }
						vx=	x;
		long long int		d = Zu -x;	/*	inclusion operation to initialize prefix field x00..x07 with value _0					*/
/*		vector x does not exist			Op#	E []				A []			B []				RW []	O/I []		L []	*/
/*	_+_		*/	if(		d >1	){		OpV6;	E[ v ]=E[ u ];		A[ v ] = d -1;	B[ v ] = B[ u ];		vNEW;	O[ v+1 ]=O[ v ];
/*			*/		 ++	izΩ;					E[ u ]=x+1;		A[ u ] -= d;	B[ u ] = 1;		uMOD;	O[ v ]=O[ u ];	I[ v ] = I[ u ];	L[ v ]=0;
/*	_+=		*/	}else if(	d==1 ){		OpV7;				    --	A[ u ];	   ++	B[ u ];			uMOD;					
/*	===		*/	}else{ ++	hit;			OpV8;
/*			*/		}																						RT return x;
		}else if(	Zu==x07 )			{OpVmax;										ASSUME_LOC( intra );		RT return x07;	//x=x07;
									}

/* prefix field x00..x0F DOES capture an existing key/value serialization for x .	*/
									ui64		_1,				_1t;
		if( x00<=	Zu )	{	/*	99.99%:	Zu is the current value of prefix field x00..x07		*/
			vx0=Zu;		if( Zu	+_0< x07 )	{ _1=			_1t= _0+1;			x = Zu +_1;	}
						else					{ _1= x07-Zu;	_1t= x07 -(Zu -A[ u ]);		x = x07;		}
		}else{			/*	0.01%:	x00 intersects Zu..E[ u ]-1; current value is 0			*/
			vx0=x00; 	if( x00	+_0< x07 )	{ _1=			_1t= _0+1;			x = x00+_1;	}
						else					{ _1=0x7F; 		_1t= x07 -(Zu -A[ u ]);	x = x07;		}
			}vx=x;

		if(			E[ u ]<=	x ){	/* step v req'd for this operation */
		    if( RW[ v ] == null )  	{	if(		ic != zc )	{									$deIce_vKEI( $ea);	//dBUG_5A("\r step v acquired w/o roll (%lld.%d) E[v: %d]=%llX	line %d\n", iC, ic, v, E[v], __LINE__);
								}else if(	iC != zC )	{			ReINTERLOC;  TRACK_iC;	DeICE0_vKEI(u,v);	//dBUG_5A("\r step v acquired w/ roll  (%lld.%d) E[v: %d]=%llX	line %d\n", iC, ic, v, E[v], __LINE__);
								}else			{												goto	_de_epiloc;
							}					}//else												dBUG_5A("\r step v already had (%lld.%d) E[v: %d]=%llX 	 line %d\n", iC, ic, v, E[v], __LINE__);
		    if(  		E[ v ] >	x ){	/*	normal serialized key-value structure: only one ic in prefix field x00..x			*/
/*!*/	    }else{	iCº=iC;	icº=ic;	/*	shit!  there's an ablative region, starting with vector [v]						*/			dBUGabSTART	
/*!*/		if(				x <	*Edge(	cube ) ){	/*	ablative region is entirely contained within cube #iC			*/
/*!*/		}else{	bal_iC=1;						/*	er.. tell SvCOMMIT to truncate cube #iC:		*/	CS = 16+O[ u ]-oC;	dBUGabEXT0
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
/*!*/_de_epiloc:		;	izΩ = u;											if( ixª==0xFFF ){	MkIn;	Oª[ u ] =O [ u ];	}
/*!*/			/*	;	xc= I[ u ];		*/									if(	iCº!=iC )				CS	-=	L[ u ];
/*!*/				if(x00<= Zu )	{	OpVEu	E[ u ]=x+1;		A[ u ]+=x-Zu;	B[ u ]=1;			uNEW
/*!*/				}else		{	OpVEv	E[ u ]=x00;					B[ u ]=x00-Zu; 	uMOD
/*!*/				++	izΩ;					E[ v ]=x+1;		A[ v ]=_1;		B[ v ]=1;			vNEW	I[ v ]=oc+zc;
															ReICEuOx(	u, v ); 	u=v++;	
/*!*/				;			}/*	Op#	E []				A []			B []				RW []	O/I []		L []	*/
/*!*/				;																			ea->loc=epi;	RT return x;
/*!*/				}
/*!*/		    ;			izΩ = v;
/*!*/		    ;			oc=I[ v ]-zc;			E[ v ] = *Edge(	cubeΩ );			TRACK_iC;
/*!*/		    }/*		^ bias oc ahead of "TRACK_iC;" so not to track the part of cube iCº to be truncated	*/
/*!*/_ablate:	do			{		deICE_v(	cube[ ++ic ], v );
					--	izΩ;					E[ v ]	+=		A[ v ] 	 +	B[ v ];
/*!*/					}while (				E[ v ]<=	x );											dBUGab;
/*!*/																		//	CS=pq -cube;
/*!*/		O[v+1]	= oC+(pq -cube)-16;	I[ v ]= oc+ ic;		O[ v ] = O[ v+1 ]-L[ v ];
		//	dBUG_7A("%s: %3lld.%d..%lld.%-3d ablated	%s line %d\n", __FUNCTION__, iCº, icº, iC, ic-1, __FILE__, __LINE__ );
/*!*/		}

	_op_v:	;					Zzv	=	E[ v ]-B[ v ]-1;
			if(		Zu	>=	x00 )	{/*	x = Zu +	_1;		99.99%:	Zu is the current value of prefix field x00..x07		*/	
/*		encoding unit u swept 			Op#	E []				A []			B []				RW []	O/I []		L []	*/
															A[ u ]+=_1;					uMOD
/*	_>_==	*/	if(			x <	Zzv)	{OpV_uv	E[ u ]=x+1;		A[ v ]=Zzv-x;	B[ u ]=1;			vMOD

/*	_-_-=  	*/	}else if(		x !=	Zzv)	{OpV_u	E[ u ]=E[ v ];	/*	A[ v ]=0;	*/	B[ u ]=E[ v ]-x;		vNUL	O[v]=O[v+1];	L[v]=L[v+1];
					  --	izΩ;			
/*	_-_==  	*/	}else				{OpV_u1	E[ u ]=E[ v ];	/*	A[ v ]=0;	*/	B[ u ]=B[ v ]+1;	vNUL	O[v]=O[v+1];	L[v]=L[v+1];
					  --	izΩ;			}
			}else				{/*	x = x00+	_1;		0.01%:	x00 originates in Zu..E[ u ]-1; current value is 0		*/
/*		encoding unit u splits 			Op#	E []				A []			B []				RW []	O/I []		L []	*/
											E[ u ]=x00;					B[ u ]=x00-Zu;	uvMOD
/*	_=-_+_=	*/	if(			x <	Zzv)	{OpVuvw	w=v+1;
											E[ w ]=E[ v ];		A[ w ]=Zzv-x;	B[ w ]=B[ v ];		wNEW	O[w+1]=O[ w ];
					++	izΩ;					E[ v ]=x+1;		A[ v ]=_1;		B[ v ]=1;					O[ w ]=O[ v ];	I[ w ] = I[ v ];	L[ w ]=0;
					if( ixª == 0xFFF ){	MkIn;			reIce_uO(	u, v );	}					/*	O[w+1]=O[ w ]=O[ v ];	questionable	*/
					else{							reIce_uOx(	u, v );	}u=v++;					//RT	ea->loc=intra;	RT return;

/*	_=-_-=  	*/	}else if(		x!=	Zzv)	{OpVuv/* E[ v ]=E[ v ]	*/	A[ v ]=_1;		B[ v ]=E[ v ]-x;
/*	_=-_==  	*/	}else				{OpVuv1/*E[ v ]=E[ v ]	*/	A[ v ]=_1;  	B[ v ]+=1;
								}	}
		}else	{/*			x >=	E[ u ]:	* step v NOT req'd */								uMOD
/*	_-==    	*/   	if(	Zu >=	x00 )	{OpV_t/*	E[ u ]=E[ u ]	*/	A[ u ]+=_1;	B[ u ]-=_1;		
/*	_=-=   	*/	}else 				{OpVv	E[ v ]=E[ u ];		A[ v ]=_1;		B[ v ]=E[ u ]-x;		vNEW	O[ v+1	]=O[ v ];	
					++	izΩ;					E[ u ]=x00;	/*	A[ u ]+=0	*/	B[ u ]=x00-Zu;				O[ v		]=O[ u ];	I[ v ] = I[ u ];	L[ v ]=0;
				}					}														//	RT	ea->loc=intra;	RT return;
		}																									RT return x;
	default:	printf("\n!%s:	invalid context: %d\n", __FUNCTION__, ea->loc );												RT return x;
	}
    #include "EaCx_undef_alias.h"
    }



		/*	The "_ablate" loop discards extraneous ICE datums beyond the first one in prefix field x00..x07— only the 1st is significant.
			These would be abnormal for ICEPack's serialized prefix fields, but this function could be applied more broadly.

				>	While it's not a critical concern from a computational complexity standpoint within the intended application,
					it would be more efficient to shift the extraneous region than clear it, as this causes work for _sv_commit_1x().
				>	The shift approach would preserve some evidence in case the extra data actually is erroneous.
				>	The shift approach would require a lot more engineering than this simple one-liner.		*/


/*	you are alive.	*/
/*	I am alive.	*/
//	............,.,............,,,,..............................