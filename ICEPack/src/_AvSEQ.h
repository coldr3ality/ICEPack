#include "dBUG.h"
extern SV	*	rSeq_SV[	10240 ]; 	// temporary holding of SV* cubes pending insertion into AV* avICE
extern SSize_t 	rSeqiSV[	5632	], iSV,	// source index of rSeq_SV 				(for each control point)
				rSeqIns[	5632	],	// the number of trailing SVs to insert		(for each control point)
				rSeqCut[	5632	],	// the number of leading SVs to remove 	(for each control point)
				rSeqSrc[	5632	],	// source index						(for each control point)
				rSeqDst[	5632	],	// destination index						(for each control point)
				dsc, /* asc, zsc, juke, pmo, */
				rel_iC,
				step_iC;			// running control point iterator

#define INIT_AvCOMMIT	rSeqCut[0]= rSeqIns[0]= rel_iC= step_iC= dsc=	0;	\
						rSeqiSV[0]= iSV=							-1;	Aº = AvARRAY( avICE );

#if defined(DEBUG_AvCOMMIT_L1)
	#define dBUG_AvPOST(		$iC,	$sv	)	cS=sprintf(aString, "\r%c	insert SV#%-6lld after #%3lld  (%+3lld %+3lld: %3lld)		in splice step %d \n",	241,	iSV,		$iC, rel_iC, rSeqIns[ dsc ],    	$iC+rel_iC+rSeqIns[ dsc ],		dsc );	AvDBUG_PUSH( aString, cS );
	#define dBUG_AvCUT1B4(	$iC		)	cS=sprintf(aString, "\r%c	delete ( 1)SV 	 before %3lld (%3lld )			\10	\10	in splice step %d \n",	241,			$iC,											$iC-1,	dsc );	AvDBUG_PUSH( aString, cS );
	#define dBUG_AvCUT_B4(	$iC,	$xC	)	cS=sprintf(aString, "\r%c	delete (%2d)SVs	 before %3lld (%3lld..%-3lld)			in splice step %d \n",	241,	$iC-$xC,	$iC,  					$xC,	      			$iC-1,	dsc );	AvDBUG_PUSH( aString, cS );
	#define dBUG_AvCUT_B4_xC(	$xC	)	cS=sprintf( aString, lightning ); cS+=sprintf( aString+cS, "\nAvCUT_B4: cannot delete elements less-than-or-equal-to last control index (xC: %lld ) < (step_iC: %lld).\n", $xC, step_iC ); AvDBUG_PUSH( aString, cS );

#else
	#define dBUG_AvPOST(		$iC,	$sv	)
	#define dBUG_AvCUT1B4(	$iC		)
	#define dBUG_AvCUT_B4(	$iC,	$xC	)
	#define dBUG_AvCUT_B4_xC(	$xC	)
#endif
#ifdef DEBUG_AvCOMMIT_L1X
	#define dBUGiR	if( iSV >=2000 ){		cS=sprintf(aString, "\r	(iSV: %lld )>=2000\n",	iSV );	AvDBUG_PUSH( aString, cS );	}
#else
	#define dBUGiR
#endif
#ifdef DEBUG_AvCOMMIT_L1XX
	#define dBUGdsc	if( dsc >=254 ){		cS=sprintf(aString, "\r	(dsc: %lld )>=254!\n",	dsc );	AvDBUG_PUSH( aString, cS );	}
#else
	#define dBUGdsc
#endif

#define	AvPOST( $iC, $sv )																			\
		if(	step_iC == $iC ){							++	rSeqIns[ dsc ];								\
		}else{	rSeqiSV[	dsc ]	=	iSV;															\
				rSeqSrc[	dsc ]	=	step_iC;		rel_iC -=					rSeqCut[ dsc ];			\
				rSeqDst[	dsc ]	=	step_iC 	+	rel_iC;											\
												rel_iC +=	rSeqIns[ dsc ];								\
/* new step	*/		++	dsc;			step_iC = $iC;			rSeqIns[ dsc ]=1;	rSeqCut[ dsc ] = 0;			dBUGdsc;	\
			}	rSeq_SV[ ++iSV ]=$sv;										dBUGiR;					dBUG_AvPOST( $iC, $sv )

#define	AvCUT1(	$iC )			SvREFCNT_dec(*( Aº+$iC ) );   											\
		if(	step_iC == $iC ){											++	rSeqCut[ dsc ];			\
		}else{	rSeqiSV[	dsc ]	=	iSV;															\
				rSeqSrc[	dsc ]	=	step_iC;		rel_iC -=					rSeqCut[ dsc ];			\
				rSeqDst[	dsc ]	=	step_iC 	+	rel_iC;											\
												rel_iC +=	rSeqIns[ dsc ];								\
/* new  step	*/		++	dsc;								rSeqIns[ dsc ]=0;	rSeqCut[ dsc ] = 1;			dBUGdsc;	\
			}						step_iC = $iC+1;		/* assumes iC will be incremented soon	*/	dBUG_AvCUT1B4( $iC	);

#define	AvCUT1B4( $iC )		SvREFCNT_dec(*( Aº+$iC-1 ) );	/* assumes iC is incremented already		*/	\
		if(	step_iC == $iC-1 ){											++	rSeqCut[ dsc ];			\
		}else{	rSeqiSV[	dsc ]	=	iSV;															\
				rSeqSrc[	dsc ]	=	step_iC;		rel_iC -=					rSeqCut[ dsc ];			\
				rSeqDst[	dsc ]	=	step_iC 	+	rel_iC;											\
												rel_iC +=	rSeqIns[ dsc ];								\
/* new  step	*/		++	dsc;								rSeqIns[ dsc ]=0;	rSeqCut[ dsc ] = 1;			dBUGdsc;	\
			}						step_iC = $iC;													dBUG_AvCUT1B4( $iC	);


#define	AvCUT_B4( $iC, $xC )								/*	$xC =$iC-$iCª;	*/						\
	if(		$xC<	$iC ){																		\
		if(	$xC<	step_iC )	{	dBUG_AvCUT_B4_xC( $xC );											\
			$xC=	step_iC;	}																	\
		if(		step_iC == $xC ){											rSeqCut[ dsc ]+= $iC-$xC;	\
		}else{ 	rSeqiSV[	dsc ]	=	iSV;															\
				rSeqSrc[	dsc ]	=	step_iC;		rel_iC -=					rSeqCut[ dsc ];			\
				rSeqDst[	dsc ]	=	step_iC 	+	rel_iC;											\
												rel_iC +=	rSeqIns[ dsc ];								\
/* new  step	*/		++	dsc;								rSeqIns[ dsc ]=0;	rSeqCut[ dsc ] = $iC-$xC;	dBUGdsc;	\
			}						step_iC = $iC;													dBUG_AvCUT_B4( $iC, $xC	)	\
		do	{						/*	printf("\rAvCUT_B4: delete #%lld (\\w Edge: %016llX)   at %s line %d\n", $xC, *Edge( SvPVbyte_nolen( *( Aº+$xC ) ) ), __FILE__, __LINE__ );	*/	\
			SvREFCNT_dec(*( Aº+$xC ) );	++$xC;													\
			} while( $xC != $iC );																	\
		}
