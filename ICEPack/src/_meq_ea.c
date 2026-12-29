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
/*	"meq" => "minus equals"	*/
#include <stddef.h>
#include <stdbool.h>
#include <stdio.h>
#include <math.h>

#include "EXTERN.h"
#include "perl.h"
#include "XSUB.h"

#include "dBUG.h"
#include "_meq.h"
									extern AV* avICE_;

ui64 _meq_ea( struct EaCx *ea, si64 _0, ui64 x00, ui64 x10 ){
	si64	Zu, Bu, Zv, d, z, _1=_0+1;
	ui64		x;
    switch( ea->loc ){
	case 0:			++	miss;		OpMe																	return -1;
	case 1:																Aº = AvARRAY( avICE );	
	_start:			zzC=(	zC =	AvFILLp(	avICE ) )-1;												if( zC==-1) 	return -1;
			MxINIT;			lo =0;	hi =	nC=zC+1;
			INIT_AvCOMMIT;				cube	=	SvPVbyte_nolen(	*	Aº );
			if(				x00	> *Edge(	cube	) ){							iC= hi>>1;			ea->loc=intra;	goto	_search;
			}else if(			x00	!=*Edge(	cube	) ){									PRIMOLOC;	ea->loc=intra;	goto	_loca;
			}else if( zC ){ zcΩ =zcOf( ( cubeΩ=	cube ) );		CSΩ= SvCUR(	svΩ = *	Aº );	iC=0;	ANTELOC(255); ea->loc=intra;
/*	_inter:	*/							cube	=	SvPVbyte_nolen( sv= *(	Aº+	iC+1 ) );	INTERLOCea(0,1);			goto	_op;
			}else{	++	miss;		OpMe																	return -1;
				}															iC= hi>>1;			ea->loc=intra; 	goto	_search;
	default:
	_next_x:	if(				x00< *Edge(	cube ) ){		/*	cube¹ is a lookahead for cube	*/	
			    if(			iC< zzC)	{		cube¹	=	SvPVbyte_nolen(	*(	Aº+ 	iC+1 ) );
/*	search	*/	if(			x >	*Edge(	cube¹ ) )	{	/*	commit & search		*/		SvCOMMIT;
														lo =iC+2;	hi =nC;		iC= ( lo+hi )>>1;
	_search:		    do{					cube	=	SvPVbyte_nolen( (sv=*(	Aº+	iC ) ) );
					if(		x00== *Edge(	cube	) ){//	zcΩ = zcOf( cube );
					    if( iC != zC )	{					zcΩ = zcOf( cube );
								cubeΩ =	cube; CSΩ =	SvCUR(	svΩ =sv ); zcΩ =zcOf( cube );	ANTELOC(255); ea->loc=intra;		/*	_inter:	*/
										cube	=	SvPVbyte_nolen( sv= *(	Aº+	iC+1 ) );	INTERLOCea(0,1);			goto	_op;
					    }else			{OpMe
					++	miss;																				return -1;
									}
					}else if(	x00< *Edge(	cube	) ){	iC=(( hi	= iC )+lo	)>>1;  if(	iC==hi ){	INTRaLOC; 				goto	_loca; 	}
					}else{/*	x00 >*Edge(	cube)	*/	iC=(( lo	= iC )+hi	)>>1;  if(	iC==lo ){	INTRaLOC1Up_EX_RET(-1);		/*	_loca:	*/
	_loca:					oc= ixº= 0;	bal_iC=0;		MxRESET;
						izΩ = zc= zcOf(  	cube	);	DeICE0_uE(	0, 1	);	u=0;	v=1;					I[ 0 ]=0;
						while( x00 >=E[ u ] ){ 			DeICE_vEI(	u, v	);	u=	v++; 	}						goto	_op;
						} }
	/* search		*/	} while( 1 );					}
				}else{
					if(		iC != zC )	{	cube¹	=	SvPVbyte_nolen(	*(	Aº+	iC+1 ) );
	/* co-epiloc	*/		if(	x00 < *Edge(	cube¹ ) )	{	CoANTELOC();		ReINTERLOC¹;  	RUN_iC;					goto	_loca;	}
					++	miss;		OpMe																	return -1;
					}				}
						izΩ_SOFT_RESET(224);			CoANTELOC();		ReINTERLOC¹;
				if(			x00 != E[ u ] )	{											RUN_iC;
					if(		x00 != *Edge(	cube¹ ) )	{/*	CoINTRaLOC(x)	*/	
					}else	/* x on 2nd edge	*/	{	CoANTELOC();		ReINTERLOC;		TRACK_iC;
													DeICE0_vKEI(u,v);										/*	goto	_op;	*/
												}
				}else		/* x on 1st edge	*/	{									TRACK_iC;
													DeICE0_vKEI(u,v);										/*	goto	_op;	*/
				}								}	CoINTRaLOC( x00 );									/*	goto	_op;	*/

	_op:							Zu =E[ u ]-B[ u ];											
							z =	Zu -x00;		//	(z) is current value.  (z< 0) means 0, but two prefix fields are adjoint in one compression run.
	if(		x10 >=	E[ u ] ){																uMOD
		if(		/* >_-_<	*/	z >_0 )	{OpM1					A[ u ]-=_1;	B[ u ]+=_1;							return Zu -_1;
		}else{/*	Vector field x00..x10-1 is underflowed by given subtrahend (_0+1), and must be deleted.						*/
			/*	As (x10 >= E[ u ] ), this prefix field spans more than one encoding unit, so we'll have to step, seek, or search.		*/
/* 		*/	if(				z >=0 )	{OpM3	/* Most probable; */
/* 		*/	}else					{OpM5	/* but alas, instead, our prefix field is adjoint with a preceding one.	Trim.	*/
					++	izΩ;		Zu =		E[ v ]=E[ u ];		A[ v ]=E[ u ]-x00;				vDEL	I[ v ]=I[ u ]; 
											E[ u ]=x00;					B[ u ]= -z;				O[v+1]=O[v];	L[v]=0;
									if(		ixª!=0xFFF )	{			ReICEuOx(	u,	v );	}
									else					{	 MkIn;	ReICEuO(	u,	v );	} u=v++;	//Oª[ v+1	]=Oª[ v ]+L[ v ];
									}
			ui64	iCº=iC, xFF=x10-1, Ac;																dBUGabSTART	
/*!*/		if(				x10< *Edge(	cube ) ){													dBUGabiC
/*!*/		}else{	bal_iC=1;	/* cause SvCOMMIT to truncate post-op cube #iCº :*/	CS = 16+O[ u ]-oC;  	dBUGabEXT0
/*!*/		    if(			iC< zzC ){			cube¹	=	SvPVbyte_nolen(		*(1+	iC +Aº ) );				dBUGab_zzC
/*!*/			if(			x10 >=*Edge(	cube¹ ) ){		ui64	_lo =iC+1, _hi =nC;		iC= ( _lo+_hi )>>1;		dBUGabEXT1		
_v_search:		    do {					cube	=	SvPVbyte_nolen(	sv =*(	iC +Aº ) );
/*!*/				if(		x10 >*Edge(	cube ) )	{	iC =( ( _lo = iC )+_hi )>>1;	if(	iC !=_lo )	continue;
/*!*/											if(	iC !=zC ){	ReINTERLOC;	}else		goto	_exo;
/*!*/				}else if(	x10 !=*Edge(	cube ) )	{	iC =( ( _hi = iC )+_lo )>>1;	if(	iC !=_hi )	continue;
/*!*/														ReANTELOC;
/*!*/				}else						{ if(	iC !=zC ){	ReINTERLOC;	}else		goto	_exo;
/*!*/											}
break;				} while( 1 );
/*!*/			}else							{			ReINTERLOC¹;}
/*!*/		    }else								{ if(	iC !=zC ){	ReINTERLOC;	}else		goto	_exo;
/*!*/											}
/*!*/		    if( iC ==zC &&	x10 >=*Edge(	cube ) ){				TRACK_iC;
_exo:				izª= izΩ= u-1;		OpMe																	dBUG_MkIn;
/*!*/				if( RW[ u ]==del ){		inª = u;	ixH	= v;	}
/*!*/				else{				inª =		ixH	= u;	}	if( ixª==0xFFF){ ixª = u;		Oª[	inª ] =O[ inª ];	}
/*!*/								CS =O[	ixH ] +16 -oC;  	icO = zc; iCO = zC;									dBUG_MkOut(9);
/*!*/				SvCUR_set(	sv,	CS );														ea->loc=exo;	return -1;
/*!*/				}
/*!*/		    ;			izΩ = u;
/*!*/		    ;		oc=I[ u ]-zc;			    	E[ u ] = *Edge(	cubeΩ );			TRACK_iC;
/*!*/		    }	/*	^ bias oc ahead of "TRACK_iC;" so not to track the part of cube iCº to be truncated	*/
				/*					Op#	E []				A []			B []				RW []	O/I []		L []	*/
_ablate:		do			{ unsigned char Lc;
						deICE(			cube[ ++ic ],			Ac,			B[ u ],	Lc );
					--	izΩ;					E[ u ]	+=		Ac		 +	B[ u ];
/*!*/					} while(				E[ u ]<= x10 );									vNUL	I[ v ]= oc+ ic;	dBUGab
			;		Zv =E[ u ]-B[ u ];																O[ v	] = oC+(	pq -cube)-16;
/* ->_<_	*/	if(		Zv	>= 	x10 )	{OpM7					A[u]+=Zv -Zu;
/* ->_<-	*/	}else					{OpM9					A[u]+=x10-Zu;	B[ u ]=E[ u ]-x10;
				/*	--	izΩ;	*/		}													uMOD
	/*		return:  	:		:			:				:					:						:	*/	return -1;
			}
	}else{/*	x10 is less-than E[ u ]— we won't need to step/search/scan again to locate the end of the field.	*/
						d =	E[ u ]-x10;
		if(		B[ u ] >	d ){										Bu	=	B[ u ]-d;
/* >_-_<	*/	if(				z >_0 )	{OpM1					A[ u ]-=_1;	B[ u ]+=_1;		uMOD				return Zu -_1;
/* _>_<-	*/	}else if(			z >=0 )	{OpM2					A[u]+=B[u]-d;	B[ u ] =d;			uMOD
/* ->_<-	*/	}else					{OpM4	E[ u ]=x10-A[ v ];				B[ u ] =-z;		uMOD	//	"if the middle part of vector u captured by [x00..x10-1] will shift left far enough to be erased"
											E[ v ]=E[ u ];		A[v]=B[u]+z-d;	B[ v ] =d;			vMOD

									SV* iceB4	= newRV_inc( (SV*) avICE_ );
									SV* dump	= toHex( iceB4 );
									printf("\n*	OpM4 precursor (jus sayin'):\n[");
									print_rvAv( dump );	
									printf("\n], [ %llX ]\n", x00|_0 );
									}
		}else						{OpMx		//	"if no part of vector u is captured by x00..x0F, do nothing"
					++	miss;		}																		return -1;
	    }	}		/*					Op#	E []				A []			B []				RW []	O/I []		L []	*/
																											return E[ u ]-1;
/*	STOP	*/
/*	MAKING	*/
/*	THAT	*/
/*	BIG		*/
/*	FACE!!!	*/
	}




//	.,..................