#include <stddef.h>
#include <stdbool.h>
#include <stdio.h>
#include <math.h>

#include "EXTERN.h"
#include "perl.h"
#include "XSUB.h"

#include "dBUG.h"
#include	"_set.h"

void	_set_ea¹( struct EaCx¹ *ea, ui64 x ){
  #include "EaCx_def_alias.h"
    switch( ea->loc ){
	case 0:	/* state 0, "_epi_del" isn't used by additive methods;		*/
	case 1:																Aº = AvARRAY( avICE );	
	_start:	MxINIT¹;				zzC=(	zC =	AvFILLp(	avICE ) )-1;/*	a=E_=0;	AvICExt( x, pq, pk, buf, E_, avArg, a, za );	*/
			if( zC ==-1) 	{		OpEu	cubeΩ = nube;					u=uº; v=vº;   CSΩ = CS= oC=	Oª[ uº ] =O [ uº ] =O[vº]=16;
						if( !AvALLOC( avICE ) || AvMAX( avICE )<=0	){			av_extend( avICE, 0 );	}
						AvFILLp( avICE ) = zC =0;				sv = 	*(	Aº=AvARRAY( avICE ) )= newSVpvn( nube, 16); 
						inª=ixª= ixº= 0;			E[uº] =x+1;		A[uº]=x;		B[uº]=1;		RW[uº]=mod;	I[ uº ] =0;
						izª=izΩ=zc=zcΩ=-1;	cube = SvPVbyte_nolen(	sv );			iCª=	iC=0;	SvCUR_set( sv,16);	ea->loc=3; RT	return;
						}

								lo =0;	hi =	nC=zC+1;												ea->loc=4;
			INIT_AvCOMMIT;				cube	=	SvPVbyte_nolen(	*	Aº );	// so, x is probably not in cube 0, but we handle it now to eliminate a special case within INTRaLOC, which is a search entrance.
			if(				x >	*Edge(	cube	) ){							iC= hi>>1;				goto	_search;
			}else if(			x !=	*Edge(	cube	) ){									PRIMOLOC;		goto	_loca;
			}else if( zC ){ zcΩ =zcOf( ( cubeΩ=	cube ) ); CSΩ=	SvCUR(	svΩ = 	*	Aº );	iC=0;					goto	_anteloc;
			}else				{Op3;	  			 								PRIMOLOC;		goto	_epiloc;
								}
	case 2:	if(				x !=	*Edge(	cubeΩ	) ){							++iC; 	ReICEΩz; ea->loc=4; goto	_next_x;	}
			if(	iC != zC )	{	/*	Op#		E []				A []			B []				RW []	O/I []		L []	*/
	_inter:
/*	=+|_	*/	if(		A[ uº] >1)	{Op0;	 ++	*Edge(	cubeΩ); --A[ uº];	   ++	B[ tº];
				}else{		/*	returning to intralocal context post-op:	*/			++iC; 		 RW[ uº]=mod;	ea->loc=4;
					if(	A[ uº]==1 )	{							A[ uº]=A[ tº];	B[ uº]+=B[ tº]+1;
/*	!|+=		*/		    if( zcΩ< 1 )	{Op1;	zcΩ=-1; 										AvCUT1B4( iC );
/*	=|+=	*/		    }else		{Op2;		*Edge(	cubeΩ )-= A[ tº]	+	B[ tº];
					/*NUL-terminate	*/	cubeΩ[	O[ tº]	]=0;							dBUGsvCUR(	svΩ, O[ tº] );
					/*del keybyte zcΩ	*/	cubeΩ[	zcΩ--	]=0; 							SvCUR_set(	svΩ, O[ tº] );
								}
/*	=|==	*/		}else/* !A[ uº] */{Op9;
					++	hit;		}/*^ Abnormal encoding: null padding at non-origin.  Self-healing. */
																			
					}																			RT		return;
			}else				{Op3;	cubeΩ	=	SvPVbyte_nolen(	   *(	Aº+	iC++ ) );						_epiloc:
/*	=+|$	*/										MxRESET¹;						INTERLOC_NX¹(uº, vº);
								while( ic< zc ){			DeICE_vEI(	u, v	);	u=v++; }		MkIn;		Oª[ u ] =O [ u ];
																								Oª[ v ] =O [ u ] +L[ u ];
			/* fallthrough 	*/		}														uMOD;	ea->loc=3;
	case 3:															EPI_EA¹( $void );				RT		return;
	case 4:	/* continuing intraloc.		*/
	_next_x:	if(				x >=	*Edge(	cube ) ){		/*	cube¹ is a lookahead for cube	*/	
			    if(				iC< zzC){		cube¹	=	SvPVbyte_nolen(	*(	Aº+ 	iC+1 ) );
/*	search	*/	if(			x >	*Edge(	cube¹ ) )	{	/*	commit & search		*/		SvCOMMIT¹( ea );
														lo =iC+2;	hi =nC;		iC= ( lo+hi )>>1;
	_search:		    do{					cube	=	SvPVbyte_nolen( (sv=*(	Aº+	iC ) ) );
					if(		x ==	*Edge(	cube	) ){//	zcΩ = zcOf( cube );	this ain't right, but test
					    if( iC != zC )	{					zcΩ = zcOf( cube );
								cubeΩ =	cube; CSΩ =	SvCUR(	svΩ= sv	);		_anteloc:	ANTELOC(tº); ea->loc=2;
										cube	=	SvPVbyte_nolen( sv=*(	Aº+	iC+1 ) );	INTERLOCea(uº, vº); goto	_inter;
/*	=+|$	*/		    }else		{Op3;	cubeΩ	=	SvPVbyte_nolen(	   *(	Aº+	iC-1 ) );					goto	_epiloc;
								}
					}else if(	x <	*Edge(	cube	) ){	iC=(( hi	= iC )+lo	)>>1;  if(	iC==hi ){	INTRaLOC;		goto	_loca; 	}
					}else{ /*	x > *Edge(	cube)*/		iC=(( lo	= iC )+hi	)>>1;  if(	iC==lo  ){	INTRaLOC1Up;			_loca:
/*	_loca:	*/				oc= ixº= 0;	bal_iC=0;		MxRESET¹;			u=uº; v=vº;
						izΩ = zc = zcOf(	cube	);	DeICE0_uE(	u, v	);							I[ uº]=0;
						while( x >	E[ u ] ){				DeICE_vEI(	u, v	);	u=	v++;		}				goto	_intra;
						} }
/*	search	*/		} while( 1 );					}
				}else if(		iC != zC ){	cube¹	=	SvPVbyte_nolen(	*(	Aº+	iC+1 ) );
/*	_co-epiloc	*/	if(		x >=	*Edge(	cube¹ ) )	{	CoANTELOC();		ReINTERLOC¹;  	RUN_iC;			goto	_co_epiloc;}
				}else	{
	_co_epiloc:			ea->loc=3;					CoEPILOC();		EPI_EA¹( $void );		uMOD;	RT	return;
						}
						izΩ_SOFT_RESET(224);			CoANTELOC();		ReINTERLOC¹;
				if(			x !=	E[ u ] )	{											RUN_iC;
					if(	 	x !=	*Edge(	cube¹ ) )	{/*	CoINTRaLOC(x)	*/	
					}else	/* x on 2nd edge	*/	{	CoANTELOC();		ReINTERLOC;		TRACK_iC;
													DeICE0_vKEI(u,v);								GV	goto	_intra_v;
												}
				}else		/* x on 1st edge	*/	{									TRACK_iC;
													DeICE0_vKEI(u,v);								GV	goto	_intra_v;
				}								}	CoINTRaLOC(x);
	_intra:	/*					Op#		E []				A []			B []				RW []	O/I []		L []	*/
			if(				x !=	E[ u ] ){
				long long int	d =	E[ u ] -B[ u ] -x;
/*	_+_		*/	if(		1<	d )	{Op6;		E[ v ]=E[ u ];		A[ v ] = d -1;	B[ v ] = B[ u ];		vMOD;	O[ v+1 ]=O[ v ];	
					 ++	izΩ;					E[ u ]=x+1;		A[ u ] -= d;	B[ u ] = 1;		uNEW;	O[ v ]=O[ u ];	I[ v ] = I[ u ];	L[ v ]=0;
						izΩ_HARD_RESET_EA(64, $void);
			/*					Op#		E []				A []			B []				RW []	O/I []		L []	*/
/*	_+=		*/	}else if(	1==d )	{Op7;					    --	A[ u ];	   ++	B[ u ];			uMOD;
/*	===		*/	}else			{Op8;												
					 ++	hit;		}
			}else{				if( !RW[ v ] )	$deIce_vKEI( $ea);													_intra_v:
/*	=+_		*/	if(		A[v] >1 )	{Op4;	 ++	E[ u ];		    --	A[ v ];	   ++	B[ u ];			uvMOD;	
/*	=+=		*/	}else			{Op5; 		E[ u ] =E[ v ];					B[ u ]+= A[v]+B[v];	uMOD;	O[ v ] =O[ v+1 ];	//	O[ v ]+=L[ v ];		/*	I[u]=I[v]; fails precursor #43	*/
					if(	A[ v ]!=1	) ++	hit;													vNUL;	L[ v ] =L[ v+1 ];	//	I[ u ] =I[ v ];
					--	izΩ;	/*	Op#		E []				A []			B []				RW []	O/I []		L []	*/
				}	}/*	^ Abnormal encoding: null padding at non-origin. Self-healing.	*/								return;
		}
	printf("\n!	%s: switch broken %s line %d\n", __FUNCTION__, __FILE__, __LINE__ );	ea->loc=1;
	RT
//  #include "EaCx_undef_alias.h"
	}

void	_set_all1( ){													dBUGavCLR	dBUGinit_mx
	hit =0;
	ui64 x;
	Cx[0].loc=init;
	
	za =	AvFILLp(	avArg);								if( za ==-1)	/*	no args */		return;
	for( a=0; a<= za; ++a )	{					x =	ARG( a );
							_set_ea¹(		&Cx[0], x );
						}	_commit_ea¹(	&Cx[0] );

	}
//	.........,,..............