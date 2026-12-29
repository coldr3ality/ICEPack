/*	THE (3) LEVELS Of DEBUG:
	L1:	audit nominal activity
	L2:	audit nominal activity (more verbosely)
	L3:	silently check integrity, reporting only errors
	*/

/*	WARNING.  Most of these log new SV's to AV* avDBUG, causing memory runaway.
	It helps to use the version of "AvDBUG_PUSH" which just prints to screen, but it's much slower.
	*/

	#define	STDOUT_ENABLE				//		don't capture and hold debug info in (AV*) avDBUG, just dump it to screen
										//		it is a good idea to leav this on by default, so
	//	#define	DEBUG_SvCOMMIT_ARCH	//		_sv_commit_1x() and _sv_commit_nx() architectural integrity checks
		// leave this on until done scaling ctx

		#define	DEBUG_SvCOMMIT_ARCHX	//		izΩ_OVERRUN_PROTECT breach alert
	//	#define	DEBUG_SvCOMMIT_ARCHXX		sv, CS coherency checking and enforcement. 
										//		^ 2026-12-03 breaks _peq_ea() because _peq_ea() pre-biases CS to effect SV truncation via _sv_commit_*x().
//	#define		DEBUG_SvCOMMIT_L0		//		MkIn & MkOut
//	#define		DEBUG_SvCOMMIT_L0X	//		izΩ_OVERRUN_PROTECT message
										//		Op* flagfield reporting
	//	#define	DEBUG_SvCOMMIT_L1F	//		1X* and NX* ƒsub headers (utterly basic)
//	#define		DEBUG_SvCOMMIT_L1		//		1X* and NX* ƒsub headers (basic)
//		#define	DEBUG_SvCOMMIT_L1X	//		1X* and NX* ƒsub headers

//	#define		DEBUG_SvCOMMIT_L2		//		bulk q-data operations (XLOAD, ICEPACK, ReFLOW) in terms of total ranges	(one line ea.)
	//	#define	DEBUG_SvCOMMIT_L2X	//		bulk q-data operations (XLOAD, ICEPACK, ReFLOW) in terms of unit ranges	(multi-line)
	//	#define	DEBUG_SvCOMMIT_L2XX	//		bulk q-data operations (XLOAD, ICEPACK, ReFLOW) as atomic assignments	(many lines)


//	#define		DEBUG_SvCOMMIT_L3		//		dBUGmx (_print_mx(...) )
	//	#define	DEBUG_SvCOMMIT_L4		//	?	audit SvCOMMIT bulk SV ops (NEW_CUBE_X_AS_MODSxHPASS etc.)
//	#define		DEBUG_AvCOMMIT_L1		//		AvPOST, AvCUT _av_commit() schedule updates
	//	#define	DEBUG_AvCOMMIT_L1X	//		AvPOST iSV redline alert
	//	#define	DEBUG_AvCOMMIT_L1XX	//		AvPOST dsc redline alert
//		#define	DEBUG_AvCOMMIT_L2		//		explicit _av_commit() procedure
	//	#define	DEBUG_AvCOMMIT_L3		//	?
	//	#define	DEBUG_ACCESS_L0		//		ops
//	#define		DEBUG_ACCESS_L1
	//	#define	DEBUG_ACCESS_L1X		//		[T]RACK
	//	#define	DEBUG_ACCESS_L2		//		location and relocation events, any time cube focus changes
	//	#define	DEBUG_ACCESS_L2X		//		location and relocation events (extended)
	//	#define	DEBUG_ACCESS_L2XX		//		co-location sub-functional control logic branch of each argument (ƒSUB)
//		#define	DEBUG_ACCESS_L3		//		sanity checks and integrity validations for testing brave architectural changes
	//	#define	DEBUG_ACCESS_L4		//		check all SvCUR_set() calls before & after
//	#define		DEBUG_TRUTH_L1
//	#define		DEBUG_TRUTH_L3	//suspect.  unset precursor #0 was fatal with this on, but now that one's fixed so can't reproduce
	//	#define	DEBUG_DeICE


#if	defined( DEBUG_SvCOMMIT_L0 )	||	defined( DEBUG_SvCOMMIT_L1)	||	defined( DEBUG_SvCOMMIT_L2) 	||	defined( DEBUG_SvCOMMIT_L3)	||	defined( DEBUG_SvCOMMIT_L4)	\
								||	defined( DEBUG_AvCOMMIT_L1)	||	defined( DEBUG_AvCOMMIT_L2)	||	defined( DEBUG_AvCOMMIT_L3)	\
								||	defined( DEBUG_ACCESS_L1)	||	defined( DEBUG_ACCESS_L2)	||	defined( DEBUG_ACCESS_L3)	||	defined( DEBUG_ACCESS_L4)	\
								||	defined( DEBUG_TRUTH_L1)		||	defined( DEBUG_TRUTH_L2)		||	defined( DEBUG_TRUTH_L3)
	#define		DEBUG
	#define		dBUGavCLR				av_clear( avDBUG );
	#ifdef		STDOUT_ENABLE
		#define	dBUG_0A( $str)									printf(			$str);
		#define	dBUG_1A( $str, $1)									printf(			$str, $1);
		#define	dBUG_2A( $str, $1, $2)								printf(			$str, $1, $2);
		#define	dBUG_3A( $str, $1, $2, $3)							printf(			$str, $1, $2, $3);
		#define	dBUG_4A( $str, $1, $2, $3, $4)						printf(			$str, $1, $2, $3, $4 );
		#define	dBUG_5A( $str, $1, $2, $3, $4, $5)						printf(			$str, $1, $2, $3, $4, $5);
		#define	dBUG_6A( $str, $1, $2, $3, $4, $5, $6)					printf(			$str, $1, $2, $3, $4, $5, $6);
		#define	dBUG_7A( $str, $1, $2, $3, $4, $5, $6, $7)				printf(			$str, $1, $2, $3, $4, $5, $6, $7);
		#define	dBUG_8A( $str, $1, $2, $3, $4, $5, $6, $7, $8)			printf(			$str, $1, $2, $3, $4, $5, $6, $7, $8);
		#define	AvDBUG_PUSH(			$str, $len	)				printf(			$str );
		#define	AvDBUG_RESERVATION(	$str, $len, $i )				printf(			$str );
	#else
		extern STRLEN cS;
		#define	dBUG_0A( $str)							{ cS=	sprintf( aString,	$str);							av_push( avDBUG, newSVpvn( aString, cS) );	}
		#define	dBUG_1A( $str, $1)							{ cS=	sprintf( aString,	$str, $1);							av_push( avDBUG, newSVpvn( aString, cS) );	}
		#define	dBUG_2A( $str, $1, $2)						{ cS=	sprintf( aString,	$str, $1, $2);						av_push( avDBUG, newSVpvn( aString, cS) );	}
		#define	dBUG_3A( $str, $1, $2, $3)					{ cS=	sprintf( aString,	$str, $1, $2, $3);					av_push( avDBUG, newSVpvn( aString, cS) );	}
		#define	dBUG_4A( $str, $1, $2, $3, $4)				{ cS=	sprintf( aString,	$str, $1, $2, $3, $4 );				av_push( avDBUG, newSVpvn( aString, cS) );	}
		#define	dBUG_5A( $str, $1, $2, $3, $4, $5)				{ cS=	sprintf( aString,	$str, $1, $2, $3, $4, $5);				av_push( avDBUG, newSVpvn( aString, cS) );	}
		#define	dBUG_6A( $str, $1, $2, $3, $4, $5, $6)			{ cS=	sprintf( aString,	$str, $1, $2, $3, $4, $5, $6);			av_push( avDBUG, newSVpvn( aString, cS) );	}
		#define	dBUG_7A( $str, $1, $2, $3, $4, $5, $6, $7)		{ cS=	sprintf( aString,	$str, $1, $2, $3, $4, $5, $6, $7);		av_push( avDBUG, newSVpvn( aString, cS) );	}
		#define	dBUG_8A( $str, $1, $2, $3, $4, $5, $6, $7, $8)	{ cS=	sprintf( aString,	$str, $1, $2, $3, $4, $5, $6, $7, $8);	av_push( avDBUG, newSVpvn( aString, cS) );	}
		#define	AvDBUG_PUSH(			$str, $len )	av_push( avDBUG, newSVpvn( $str, $len ) );
		#define	AvDBUG_RESERVATION(	$str, $len, $i )	SvREFCNT_inc( *( AvARRAY( avDBUG) +$i ) =newSVpvn( $str, $len ) );
	#endif
#else		/*	DEBUG DISABLED								*/
	#define		dBUG_0A( $str)									printf(			$str);
	#define		dBUG_1A( $str, $1)									printf(			$str, $1);
	#define		dBUG_2A( $str, $1, $2)								printf(			$str, $1, $2);
	#define		dBUG_3A( $str, $1, $2, $3)							printf(			$str, $1, $2, $3);
	#define		dBUG_4A( $str, $1, $2, $3, $4)						printf(			$str, $1, $2, $3, $4 );
	#define		dBUG_5A( $str, $1, $2, $3, $4, $5)						printf(			$str, $1, $2, $3, $4, $5);
	#define		dBUG_6A( $str, $1, $2, $3, $4, $5, $6)					printf(			$str, $1, $2, $3, $4, $5, $6);
	#define		dBUG_7A( $str, $1, $2, $3, $4, $5, $6, $7)				printf(			$str, $1, $2, $3, $4, $5, $6, $7);
	#define		dBUG_8A( $str, $1, $2, $3, $4, $5, $6, $7, $8)			printf(			$str, $1, $2, $3, $4, $5, $6, $7, $8);
	#define		AvDBUG_PUSH(			$str, $len )				printf( $str );
	#define		AvDBUG_RESERVATION(	$str, $len, $i )				printf( $str );
	#define		dBUGavCLR			/*	av_clear( avDBUG );	*/
#endif

#ifdef DEBUG_ACCESS_L4			//	check integrity
	#define dBUGsvCUR(		$SV, $CS )		if( $CS<16 || $CS >144){		printf(	"\n!	SvCUR_set( %s, !%s:%lld )	%s line %d\n", #$SV, #$CS, $CS,  __FILE__, __LINE__ );	exit_code=99; return;		}
	#define dBUGsvCUR_RET(	$SV, $CS, $RET )	if( $CS<16 || $CS >144){		printf(	"\n!	SvCUR_set( %s, !%s:%lld )	%s line %d\n", #$SV, #$CS, $CS,  __FILE__, __LINE__ );	exit_code=99; return $RET;	}
	#define dBUG$xeqE( $x )  					if( $x< E[ u ] ){		cS=	sprintf( aString, "\r!	CoINTRaLOC( x: %d ): arg #%d is in descending order!\n", $x, a ); 	AvDBUG_PUSH( aString, cS ); }
#else
	#define dBUGsvCUR(		$SV, $CS )
	#define dBUGsvCUR_RET(	$SV, $CS, $RET )
	#define dBUG$xeqE( $x )
#endif
