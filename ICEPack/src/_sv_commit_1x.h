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

#ifdef DEBUG_SvCOMMIT_L1X
	#define dBUG_1X0	{ cS =sprintf( aString, "\n_sv_commit_1x(%3d):	locus : %3lld.%d..%lld.%-3d	 CS: %-3lld bytes\n",	\
												izΩ,			iCª, icª,		iC, icO,		 CS );				\
						cS+=sprintf( aString +cS,	"\t\x9Fsub 1X0	matrix: %5d..%-5d	\10	\10	 oC: %-3d bytes	O[inª]: %-3d\n",	\
															ixª, izª,					 oC,				O[inª]		);	\
						cS+=sprintf( aString +cS,		"			oc /iz\xEA : %5d/%-5d	\10	\10	\n",		\
															oc,		izΩ					);	\
						AvDBUG_RESERVATION( aString, cS, avdbuginx_dmarkcase);					\
						}
	#define dBUG_1X1	{cS =sprintf( aString, "\n_sv_commit_1x(%3d):	locus : %3lld.%d..%lld.%-3d	pre_xc: %3d+1	\10	\10	 pre_q: %3d	 CS: %-3lld bytes\n",	\
												izΩ,			iCª, icª,		iC, icO,		icO - icª,				 pre_q,		 CS );				\
						cS+=sprintf( aString +cS,	"\t\x9Fsub 1X1	matrix: %5d..%-5d	\10	\10	post_xc: %3d+1	\10	post_q: %3d	 oC: %-3lld bytes	O[inª]: %-3d\n",	\
															ixª, izª,					post_xc,				post_q,		 oC,				O[inª]		);	\
						cS+=sprintf( aString +cS,		"			oc /iz\xEA : %5d/%-5d	\10	 rel_c: %3d	\10	\10	 rel_q: %3d	\n",		\
															oc,		izΩ,				 rel_c,				 rel_q		);		\
						cS+=sprintf( aString +cS,		"			\10	\10	\10	\10	\10		  hp_c: %3d	\10	\10	  hp_q: %3d	\n\n",	\
																					hp_c,				  hp_q 		);		\
						AvDBUG_RESERVATION( aString, cS, avdbuginx_dmarkcase);	\
						}
	#define dBUG_1X2L {cS =sprintf( aString,"\n_sv_commit_1x(%3d):	 locus : %3lld.%d..%lld.%-3d	 pre_c: %3d	\10	\10	 pre_q: %3d	    CS: %-3lld bytes\n",	\
												izΩ,			 iCª, icª,		iC, icO,		 pre_c,				 pre_q,		    CS );				\
						cS+=sprintf( aString +cS,	"\t\x9Fsub 1X2L	 matrix: %5d..%-5d	\10	\10	post_c: %3d	\10	\10	post_q: %3d	   CS\xA7: %-3d bytes ( O\xA6[ ix\xEA ] )\n",		\
															 ixª, izª,					post_c,				post_q,		   Oª[ixΩ]						);	\
						cS+=sprintf( aString +cS,		"			oc /iz\xEA: %5d/%-5d	\10	 rel_c: %3d	\10	\10	 rel_q: %3d	   CS\xEA: %-3lld bytes ( CS +16 -	( O\xA6[ ix\xEA ]: %d ) )\n",	\
															oc,		izΩ,				 rel_c,				 rel_q,		   CSΩ,					Oª[ ixΩ ]			);	\
						cS+=sprintf( aString +cS,		"			\10	\10	\10	\10	\10			\10	\10	\10	\10	  hp_q: %3d\n",		\
																										hp_q		);	\
						AvDBUG_RESERVATION( aString, cS, avdbuginx_dmarkcase); \
						}
	#define dBUG_1X2H {cS =sprintf( aString,"\n_sv_commit_1x(%3d):	 locus : %3lld.%d..%lld.%-3d	 pre_c: %3d	\10	\10	 pre_q: %3d	 CS: %-3lld bytes\n",	\
												izΩ,			 iCª, icª,		iC, icO,		pre_c,				pre_q,		 CS	);				\
						cS+=sprintf( aString +cS,	"\t\x9Fsub 1X2H	 matrix: %5d..%-5d	\10	\10	post_c: %3d	\10	\10	post_q: %3d	CS\xA7: %-3lld bytes ( O\xA6[ ix\xEA ]: %d )\n",	\
															 ixª, izª,					post_c,				post_q,		O[ixΩ],		Oª[ ixΩ ]		);	\
						cS+=sprintf( aString +cS,		"			oc /iz\xEA: %5d/%-5d		rel_c: %3d	\10	\10	 rel_q: %3d	CS\xEA:	%-3lld bytes ( CS	+rel_q( %d ) +16	-O[ix1]( %d ) )	\n",	\
															oc,		izΩ,				rel_c,				rel_q,		CSΩ,						rel_q,			O[ixΩ]		);	\
						cS+=sprintf( aString +cS,		"			\10	\10	\10	\10	\10		rel\xEA_c: %3d	\n",	\
																					relΩ_c			);	\
						cS+=sprintf( aString +cS,		"			\10	\10	\10	\10	\10		 lp\xEA_c: %3d	\10	 hp\xEA_q: %3d	\n",	\
																					 lpΩ_c,				 hpΩ_q			);	\
						AvDBUG_RESERVATION( aString, cS, avdbuginx_dmarkcase);			\
						}
	#define dBUG_1X2M {cS =sprintf( aString,"\n_sv_commit_1x(%3d):	 locus : %3lld.%d..%lld.%-3d	  zc-ic\xA6 %3d	\10	\10	 pre\xEA_c: %3d	  pre_q: %3d	\10	 CS: %-3lld bytes\n",	\
												izΩ,			 iCª, icª,		iC, icO,		  zc-icª,					 preΩ_c,			  pre_q,			 CS				);	\
						cS+=sprintf( aString +cS,	"\t\x9Fsub 1X2M	 matrix: %5d..%-5d	\10	\10	post\xA7_xc: %3d	\10		post\xEA_c: %3d	post\xEA_q: %3d	CS\xA7 (O\xA6[ix1]): %-3d bytes\n",	\
															 ixª, izª,					postº_xc,					postΩ_c,			postΩ_q,			Oª[ixΩ]			);	\
						cS+=sprintf( aString +cS,		"			oc /iz\xEA: %5d/%-5d	\10	   rel_c: %3d	\10	\10	\10	   hp_c: %3d	\10	  hp\xEA_q: %3d	CS\xEA: %-3lld bytes\n",	\
															oc,		izΩ,				   rel_c,				 	  hp_c,			  hpΩ_q,			CSΩ				);	\
						cS+=sprintf( aString +cS,		"			ix\xA7/iz\xA7: %5d/%-5d	\n",	\
															ixº,		izº				);	\
						AvDBUG_RESERVATION( aString, cS, avdbuginx_dmarkcase); \
						}
	#define dBUG_1X3	{	short	preº_q,	pre¹_q,	preΩ_q,			\
								relº_q,	rel¹_q,	relΩ_q;			\
						if(		ixª >=ix¹ ){	postº_xc=-1;		preº_q = 0;				pre¹_q =  O[ iz¹ ]-O[ ixª ];	preΩ_q = O[ inª ]-O[ ix² ];	postΩ_xc = izª-ixΩ;	\
						}else{				postº_xc	= izº - ixª;	preº_q = O[ ix¹ ]-O[ ixª ];		\
							if(	izª >= iz¹ ){											pre¹_q = O[ iz¹ ]-O[ ix¹ ];		preΩ_q = O[ inª ]-O[ ix² ];	postΩ_xc = izª-ixΩ;	\
							}else{													pre¹_q = O[ inª ]-O[ ix¹ ];		preΩ_q = 0;				postΩ_xc = -1;	\
							}	}	\
						relº_q = postº_q-preº_q;	rel¹_q = post¹_q-pre¹_q;	relΩ_q = postΩ_q-preΩ_q;	\
						cS =sprintf( aString,"\n_sv_commit_1x(%3d):	locus : %3lld.%d..%lld.%-3d	%3d.%d..%d.%-3d	\10	%3d.%d..%d.%-3d	%3d.%d..%d.%-3d	\n",		\
												izΩ,			iCª, icª,		iC, icO,		0,0,		0,0,			0,0,		0,0,		0,0,		0,0			);	\
						cS+=sprintf( aString +cS,	"\t\x9Fsub 1X3-%c%c%c\tmatrix: %5d..%-5d \10 \10	%5d..%-5d	\10	\10	%5d..%-5d	\10	%5d..%-5d		\n",		\
						64+(	subcase&7),		64+( (subcase>>3)&7),	\
						64+( (subcase>>9)&7), 					ixª, izª,					0, 	/*izº*/ ix¹-1,		ix¹,		iz¹,		ixΩ, 	izΩ				);	\
						cS+=sprintf( aString +cS,		"			oc /iz\xEA: %5d/%-5d		  pre\xA7_c: %3d	\10	  pre1_xc: %3d	 pre\xEA_c: %3d	CS: %-3lld bytes  CS1: %-3lld bytes  CS\xEA: %-3lld bytes\n",	\
															oc,		izΩ,			/*	  preº_c,*/ zc-icª, 		  pre¹_xc,			 preΩ_c,			CS,				CS¹,			CSΩ				);	\
						cS+=sprintf( aString +cS,		"			\10	\10	\10	\10	\10		 post\xA7_xc: %3d	\10	 post1_xc: %3d 	post\xEA_xc: %3d	\n",		\
																					 postº_xc,			 post¹_xc,		postΩ_xc			);	\
						cS+=sprintf( aString +cS,					"						  pre\xA7_q: %3d	\10	   pre1_q: %3d 	 pre\xEA_q: %3d	\n",		\
																					  preº_q,				   pre¹_q,			 preΩ_q				);	\
						cS+=sprintf( aString +cS,		"			ix\xA7/iz\xA7:			\10	 post\xA7_q: n/a	\10	  post1_q: %3d 	post\xEA_q: n/a	\n",		\
															ixº,		izº,				 postº_q,				  post¹_q,			postΩ_q				);	\
						cS+=sprintf( aString +cS,					"						  rel\xA7_q: n/a	\10	   rel1_q: %3d  \10	 rel\xEA_q: n/a	\n",		\
																					  relº_q,				   rel¹_q,			 relΩ_q				);	\
						cS+=sprintf( aString +cS,					"						   hp\xA7_q: n/a	\10	    hp1_q: %3d  \10	  hp\xEA_q: n/a	\n",		\
																				/*	   hpº_q,	*/			    hp¹_q		/*	  hpΩ_q	*/			);	\
						AvDBUG_RESERVATION( aString, cS, avdbuginx_dmarkcase); 	\
						}
	#define dBUG_1X4	{	short	preº_q,	pre¹_q,	pre²_q,					\
								relº_q,	rel¹_q,	rel²_q,	relΩ_q;			\
						char		preº_xc;									\
						if(		ixª >=ix¹ ){	postº_xc = preº_xc = -1;	preº_q = 0;				pre¹_q =  O[ iz¹ ]-O[ ixª ];	\
						}else{				postº_xc	= izº - ixª;		preº_q = O[ ix¹ ]-O[ ixª ];		\
							if(	izª >= iz¹ ){												pre¹_q = O[ ix² ]-O[ ix¹ ];		\
							}else{														pre¹_q = O[ inª ]-O[ ix¹ ];		\
							}	}	\
						if(		izª<= iz² ){	pre²_q = O[ inª ] - O[ ix² ];	preΩ_q=postΩ_q=0;	}	\
						else{				pre²_q = O[ ixΩ ] - O[ ix² ];						}	\
						relº_q = postº_q-preº_q;	rel¹_q = post¹_q-pre¹_q;		relΩ_q = postΩ_q-preΩ_q;		\
						\
						cS =sprintf( aString,"\n_sv_commit_1x(%3d):\t locus : %3lld.%d..%lld.%-3d	  pre\xA7_xc: %3d	\10	  pre1_xc: %3d	  pre\xFD_xc: %3d	  pre\xEA_c: %3d	CS: %-3lld bytes  CS1: %-3lld bytes  CS\xB2: %-3lld bytes  CS\xEA: %-3lld bytes\n",				\
												izΩ,			 iCª, icª,		iC, icO,		  preº_xc,				  pre¹_xc,			  pre²_xc,			  preΩ_c,		CS,			CS¹,			CS²,			CSΩ				);			\
						cS+=sprintf( aString +cS,		"	 		 matrix: %5d..%-5d \10 \10	 post\xA7_xc: %3d	\10	 post1_xc: %3d	 post\xFD_xc: %3d	 post\xEA_xc: %3d \n",			\
															 ixª, izª,    				  postº_xc,			 post¹_xc,		 post²_xc,		 postΩ_xc				);	\
						cS+=sprintf( aString +cS,		"			oc /iz\xEA: %5d/%-5d		\n",	\
															oc,		izΩ				);	\
						\
						cS+=sprintf( aString +cS,	"\t\x9Fsub 1X%d-%c%c%c%c	\10				 post\xA7_q: %3d	\10	 post1_q: %3d	\10	  post\xFD_q: %3d	 post\xEA_q: %3d\n\n",	\
						endo_C+4, 64+( subcase&7),		64+( (subcase>>3)&7),				\
								64+( (subcase>>6)&7),	64+( (subcase>>9)&7),				 postº_q,				post¹_q,			  post²_q,			  postΩ_q			);	\
						AvDBUG_RESERVATION( aString, cS, avdbuginx_dmarkcase); \
						}
#else
	#ifdef DEBUG_SvCOMMIT_L1
	#define dBUG_1X0	{ cS =sprintf( aString, "\n_sv_commit_1x(%3d):	locus : %3lld.%d..%lld.%-3d	 CS: %-3lld bytes\n",	\
												izΩ,			iCª, icª,		iC, icO,		 CS );				\
						cS+=sprintf( aString +cS,	"\t\x9Fsub 1X0	matrix: %5d..%-5d	\10	\10	 oC: %-3d bytes	O[inª]: %-3d\n",	\
															ixª, izª,					 oC,				O[inª]		);	\
						cS+=sprintf( aString +cS,		"			oc /iz\xEA: %5d/%-5d	\10	\n",		\
															oc,		izΩ					);	\
						AvDBUG_RESERVATION( aString, cS, avdbuginx_dmarkcase);					\
						}

	#define dBUG_1X1	{ cS =sprintf( aString, "\n_sv_commit_1x(%3d):	locus : %3lld.%d..%lld.%-3d	 CS: %-3lld bytes\n",	\
												izΩ,			iCª, icª,		iC, icO,		 CS );				\
						cS+=sprintf( aString +cS,	"\t\x9Fsub 1X1	matrix: %5d..%-5d	\10	\10	 oC: %-3d bytes	O[inª]: %-3d\n",	\
															ixª, izª,					 oC,				O[inª]		);	\
						cS+=sprintf( aString +cS,		"			oc /iz\xEA: %5d/%-5d	\10	\n",		\
															oc,		izΩ					);	\
						AvDBUG_RESERVATION( aString, cS, avdbuginx_dmarkcase);					\
						}

	#define dBUG_1X2L { cS =sprintf( aString,"\n_sv_commit_1x(%3d):	 locus : %3lld.%d..%lld.%-3d	    CS: %-3lld bytes		\n",	\
												izΩ,			 iCª, icª,		iC, icO,		    CS );					\
						cS+=sprintf( aString +cS,	"\t\x9Fsub 1X2L	 matrix: %5d..%-5d	\10	\10	   CS\xA7: %-3d bytes	\n",	\
															 ixª, izª,					   Oª[ixΩ]				);	\
						cS+=sprintf( aString +cS,		"			oc /iz\xEA: %5d/%-5d	\10	   CS\xEA: %-3d bytes	\n",	\
															oc,		izΩ,				   CSΩ				);	\
						AvDBUG_RESERVATION( aString, cS, avdbuginx_dmarkcase); \
						}


	#define dBUG_1X2H { cS =sprintf( aString,"\n_sv_commit_1x(%3d):	 locus : %3lld.%d..%lld.%-3d	 CS: %-3lld bytes\n",	\
												izΩ,			 iCª, icª,		iC, icO,		 CS	);				\
						cS+=sprintf( aString +cS,	"\t\x9Fsub 1X2H	 matrix: %5d..%-5d	\10	\10	CS\xA7: %-3lld bytes ( O\xA6[ ix1 ]: %d )\n",	\
															 ixª, izª,					O[ixΩ],		Oª[ ixΩ ]		);	\
						cS+=sprintf( aString +cS,		"			oc /iz\xEA: %5d/%-5d			CS\xEA:	%-3d bytes ( CS	+rel_q( %d ) +16	-O[ix1]( %d ) )	\n",	\
															oc,		izΩ,				CSΩ,						rel_q,			O[ixΩ]		);	\
						AvDBUG_RESERVATION( aString, cS, avdbuginx_dmarkcase);			\
						}
	#define dBUG_1X2M { cS =sprintf( aString,"\n_sv_commit_1x(%3d):	 locus : %3lld.%d..%lld.%-3d	   CS: %-3lld bytes\n",	\
												izΩ,			 iCª, icª,		iC, icO,		   CS				);	\
						cS+=sprintf( aString +cS,	"\t\x9Fsub 1X2M	 matrix: %5d..%-5d	\10	\10	CS\xA7 (O\xA6[ix1]): %-3d bytes\n",	\
															 ixª, izª,					Oª[ixΩ]			);	\
						cS+=sprintf( aString +cS,		"			oc /iz\xEA: %5d/%-5d	\10	\10	CS\xEA: %-3d bytes\n",	\
															oc,		izΩ,				CSΩ				);	\
						cS+=sprintf( aString +cS,		"			ix\xA7/iz\xA7: %5d/%-5d	\n",	\
															ixº,		izº				);	\
						AvDBUG_RESERVATION( aString, cS, avdbuginx_dmarkcase); \
						}

	#define dBUG_1X3	{ cS =sprintf( aString,"\n_sv_commit_1x(%3d):	locus : %3lld.%d..%lld.%-3d	\n",		\
												izΩ,			iCª, icª,		iC, icO		);		\
					cS+=sprintf( aString +cS,	"\t\x9Fsub 1X3-%c%c%c\tmatrix: %5d..%-5d \10 \10	\n",		\
						64+(	subcase&7),		64+( (subcase>>3)&7),								\
						64+( (subcase>>9)&7), 					ixª, izª					);		\
						cS+=sprintf( aString +cS,		"			oc /iz\xEA: %5d/%-5d		\10	CS: %-3lld bytes  CS1: %-3lld bytes  CS\xEA: %-3lld bytes\n",		\
															oc,		izΩ,				CS,				CS¹,			CSΩ				);	\
						cS+=sprintf( aString +cS,					"ix\xA7/iz\xA7: %5d/%-5d	\n",		\
															ixº,		izº				);		\
						AvDBUG_RESERVATION( aString, cS, avdbuginx_dmarkcase); 					\
						}
	#define dBUG_1X4	{ cS =sprintf( aString,"\n_sv_commit_1x(%3d):	 locus : %3lld.%d..%lld.%-3d	CS: %-3lld bytes  CS1: %-3lld bytes  CS\xB2: %-3lld bytes  CS\xEA: %-3lld bytes\n",				\
												izΩ,			 iCª, icª,		iC, icO,		CS,			CS¹,			CS²,			CSΩ				);			\
						cS+=sprintf( aString +cS,		"	 		 matrix: %5d..%-5d \10 \10	\n",		\
															 ixª, izª					);		\
						cS+=sprintf( aString +cS,		"			oc /iz\xEA: %5d/%-5d		\n",		\
															oc,		izΩ				);		\
						cS+=sprintf( aString +cS,	"\t\x9Fsub 1X%d-%c%c%c%c	\10				\n\n",	\
				endo_C+4, 64+( subcase&7),		64+( (subcase>>3)&7),								\
						64+( (subcase>>6)&7),	64+( (subcase>>9)&7)						);		\
						AvDBUG_RESERVATION( aString, cS, avdbuginx_dmarkcase); 					\
						}
	#else
		#ifdef DEBUG_SvCOMMIT_L1F
			#define dBUG_1X0		cS=sprintf( aString, "10 \r");		AvDBUG_PUSH( aString, cS );
			#define dBUG_1X1		cS=sprintf( aString, "11 \r");		AvDBUG_PUSH( aString, cS );
			#define dBUG_1X2L	cS=sprintf( aString, "1L \r");		AvDBUG_PUSH( aString, cS );
			#define dBUG_1X2H	cS=sprintf( aString, "1H \r");	AvDBUG_PUSH( aString, cS );
			#define dBUG_1X2M	cS=sprintf( aString, "1M \r");	AvDBUG_PUSH( aString, cS );
			#define dBUG_1X3		cS=sprintf( aString, "13 \r");		AvDBUG_PUSH( aString, cS );
			#define dBUG_1X4		cS=sprintf( aString, "14 \r");		AvDBUG_PUSH( aString, cS );
		#else
			#define dBUG_1X0
			#define dBUG_1X1
			#define dBUG_1X2L
			#define dBUG_1X2H
			#define dBUG_1X2M
			#define dBUG_1X3
			#define dBUG_1X4
		#endif
	#endif
#endif

#ifdef DEBUG_SvCOMMIT_L4
	#define dBUG_MOD_Aº			cS=sprintf( aString, "\r<MOD_CUBE_0_AS_LPASS>\n");				AvDBUG_PUSH( aString, cS );
	#define dBUG_MOD_Aº_CLOSE	cS=sprintf( aString, "\r	</MOD_CUBE_0_AS_LPASS>\n");				AvDBUG_PUSH( aString, cS );
	#define dBUG_MOD_Bº			cS=sprintf( aString, "\r<MOD_CUBE_0_AS_LPASSxMODS>\n");			AvDBUG_PUSH( aString, cS );
	#define dBUG_MOD_Bº_CLOSE	cS=sprintf( aString, "\r	</MOD_CUBE_0_AS_LPASSxMODS>\n");		AvDBUG_PUSH( aString, cS );
	#define dBUG_NEW_EΩ			cS =  sprintf( aString, "\r<NEW_CUBE_\xEA_AS_HIGHPASS> iC: %lld\n", iC );				AvDBUG_PUSH( aString, cS );
	#define dBUG_NEW_EΩ_CLOSE	cS = sprintf( aString, "\r	</NEW_CUBE_\xEA_AS_HIGHPASS>\n");				AvDBUG_PUSH( aString, cS );
	#define dBUG_NEW_DΩ	cS = sprintf( aString, "\r<NEW_CUBE_\xEA_AS_MODSxHPASS> iC: %lld	\n", iC );			\
			cS+=	sprintf( aString+cS,	"alt:	( hp\xEA_q: %d )	= ( CS: %d )			\10	- ( O[ ixH:%d]: %d )	-16;	\n\n",	\
										hpΩ_q,				CS,					ixH, O[ ixH ]			);	\
			cS+=	sprintf( aString+cS,	"	( hp\xEA_q: %d )	= ( CS: %d )			\10	- ( pre\xEA_q: %d )	-16;	\n\n",	\
										hpΩ_q,				CS,					preΩ_q				);	\
			cS+=	sprintf( aString+cS,	"	( post\xEA_q: %d )	= ( O\xA6[ in\xA6: %d ]: %d )	- ( O\xA6[ ix\xEA: %d ]: %d );	\n",	\
										postΩ_q,				inª,	Oª[ inª ],		ixΩ, Oª[ ixΩ ]			);	\
			cS+=	sprintf( aString+cS,	"	( pre\xEA_xc: %d )				\n",	\
										preΩ_xc						);	\
		AvDBUG_PUSH( aString, cS );

	#define dBUG_NEW_DΩ_CLOSE	cS = sprintf( aString, "\r	</NEW_CUBE_\xEA_AS_MODSxHPASS>\n");			AvDBUG_PUSH( aString, cS );
#else
	#define dBUG_MOD_Aº
	#define dBUG_MOD_Aº_CLOSE
	#define dBUG_MOD_Bº
	#define dBUG_MOD_Bº_CLOSE
	#define dBUG_NEW_EΩ
	#define dBUG_NEW_EΩ_CLOSE
	#define dBUG_NEW_DΩ
	#define dBUG_NEW_DΩ_CLOSE
#endif

#ifdef DEBUG_SvCOMMIT_L3		//	paranoid integrity checks which are silent until there's a problem
	#define dBUG_1X3_XCª_SW						if( ixª >= iz¹){	printf( lightning );	printf("!	ixª( %d ) must be less-than iz¹( %d ).  invalid value for izΩ (%d) within subcase 1X3 of %s: %s line %d \n",		ixª,	iz¹,	izΩ, __FUNCTION__, __FILE__, __LINE__ );	}	\
												if( izª <= ix¹){	printf( lightning );	printf("!	izª( %d ) must be greater-than ix¹( %d ).  invalid value for izΩ (%d) within subcase 1X3 of %s: %s line %d \n",	izª,	ix¹,	izΩ, __FUNCTION__, __FILE__, __LINE__ );	}
#else
	#define dBUG_1X3_XCª_SW
#endif

// the following(4) macros are fragment-generating code blocks shared within _sv_commit() by main cases 1X2H, 1X2M, 1X3 and 1X4.

/*		NEW_CUBE_Ω_AS_MODSxHPASS()		*/
#define	NEW_CUBE_Ω_AS_MODSxHPASS()		\
			preΩ_q	=	O[	ixH	]	-		oC;						hpΩ_q	=		CS-16	-		preΩ_q;		\
			postΩ_q	=	Oª[	inª	]	-	Oª[	ixΩ	];		CSΩ=16+	hpΩ_q + postΩ_q;					\
			pΩ=( cubeΩ	= SvPVbyte_nolen(	svΩ = newSVpvz(	CSΩ |0x6 ) ) )+16;	SvCUR_set( svΩ, CSΩ );			dBUGsvCUR( svΩ, CSΩ );	\
			postΩ_xc	= 		izª		-		ixΩ;			cubeΩ[	CSΩ ]=0;							\
			relΩ_c		=	postΩ_xc	-		icO;			\
			hpΩ_c		=		zc		-		icO;													dBUG_NEW_DΩ	\
			\
			if( hpΩ_c ){	enXhp	=	postΩ_xc| ( hpΩ_c<< 3 );											*Edge( cubeΩ ) = *Edge( cube ); 	/* Edge of [iC] is conserved */	\
				if(	relΩ_c< 0){		bs = ( -relΩ_c ) << 3;	hipa = *( (ui64*) cube ) >>bs;	}	\
				else{				bs =   relΩ_c	<< 3;	hipa = *( (ui64*) cube )<< bs;	}	\
				switch(	enXhp	){	SwCASE_LPXOVER_10Y( hipa,					*( (ui64*)( K +ixΩ ) ),	*( (ui64*) cubeΩ )  )  	}			\
			}else{				/*	^lowpass crossover wye	 ^high passthrough, shifted	^low inclusion src		^wye output		*/	*Edge( cubeΩ ) = E[ izª ];		/* Edge changed			*/	\
				switch(	postΩ_xc ){	SwCASE_LOWPASS_1I(							*( (ui64*)( K +ixΩ ) ),	*( (ui64*) cubeΩ )	)	}			\
				}				/*	^lowpass inline assignment						^definitive src			^trimmed output	*/	\
			if(		postΩ_q	)	{	iCEpACK( pΩ,	ixΩ, izª, inª,			cubeΩ );												\
								}/*	^re-pack modified q-data vectors ixΩ..izª to cubeΩ[ 16..16+postΩ_q-1 ]	*/									\
			if(		hpΩ_q	)	{	XLOAD(	pΩ,	O[ ixH ],		hpΩ_q,	cube,	cubeΩ );				\
								}/*	^crossload (hpΩ_q) high-pass bytes from *(cube+O[ ixH ] ) to *pΩ		*/	dBUG_NEW_DΩ_CLOSE

/*		NEW_CUBE_Ω_AS_HIGHPASS()		*/
#define	NEW_CUBE_Ω_AS_HIGHPASS()									hpΩ_q=CS-O[ ixΩ ];				\
														CSΩ=16+	hpΩ_q;							dBUG_NEW_EΩ	\
			pΩ=( cubeΩ	= SvPVbyte_nolen(	svΩ = newSVpvz(	CSΩ |0x6 ) ) )+16;	SvCUR_set( svΩ, CSΩ );			dBUGsvCUR( svΩ, CSΩ );	\
												cubeΩ[	CSΩ ]=0;										*Edge( cubeΩ ) = *Edge( cube );	/* set Edge() of high cube	(there is a displacement, so Edge() of pre-op cube is conserved)	*/\
			switch(	zcΩ		){		SwCASE_LOWPASS_1I(	*( (ui64*)( cube +I[	ixΩ ] ) ),						*( (ui64*)	cubeΩ )	);	 }	\
								/*	^inline lowpass		^high passthrough src							^lowpass output	*/		\
			if(		hpΩ_q )	{		XLOAD(	pΩ,	O[ ixΩ ],	hpΩ_q,		cube,	cubeΩ );				\
							}	/*	^crossload (hpΩ_q) high-pass bytes from *(cube+O[ ixΩ ] ) to *pΩ		*/	dBUG_NEW_EΩ_CLOSE


/*		MOD_CUBE_0_AS_LPASS(		ix$ )	*/
#define	MOD_CUBE_0_AS_LPASS( 		ix$ )	/*	if( ixª >izº ){	*/											dBUG_MOD_Aº	\
				switch(		zcº ){	SwCASE_LOWPASS_1IS(	*( (ui64*) cubeº )	)		}					\
				if( CS != O[	ix$ ] ){			SvCUR_set(	sv,	O[	ix$ ] );	cubeº[	O[	ix$ ] ]=0;			dBUGsvCUR( sv,  O[ ix$] );	}	\
																									dBUG_MOD_Aº_CLOSE
/*		MOD_CUBE_0_AS_LPASSxMODS()	*/
#define	MOD_CUBE_0_AS_LPASSxMODS( ix$ )																dBUG_MOD_Bº	\
				if( CS <  Oª[	ix$ ] ){ cubeº  =	SvGROW(	sv,	Oª[	ix$ ] +1 );								\
											SvCUR_set(	sv,	Oª[	ix$ ] );	cubeº[	Oª[	ix$ ] ]=0;			dBUGsvCUR( sv, Oª[	ix$ ] );	}	\
			else	if( CS != Oª[	ix$ ] ){			SvCUR_set(	sv,	Oª[	ix$ ] );	cubeº[	Oª[	ix$ ] ]=0;			dBUGsvCUR( sv, Oª[	ix$ ] );	}	\
																									\
			pº =cubeº +O[	ixª	];			postº_xc	= izº - ixª;												\
						lpXen	=	icª 	|(	postº_xc<< 3 );											\
			switch(		lpXen	){	SwCASE_LPXOVER_01T( *( (ui64*) (K+ixº) ),								*( (ui64*) cubeº)  );  }							\
								/*	^lowpass crossover tee	^high inclusion src								^low passthrough / tee output	*/				\
					postº_q		=	Oª[	ix$	]	-	Oª[ 	ixª	];										\
			if(		postº_q )	{		iCEPACK( pº, 	ixª, izº, ix$,			cubeº ); 							\
							}	/*	^re-pack modified q-data vectors ixª..izº to cubeº[ O[ ixª ]..O[ izº ] ]	 	*/	dBUG_MOD_Bº_CLOSE
