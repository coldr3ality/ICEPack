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
extern char *	opStat[];
#include "EaCx.h"
extern	bool	trace;
extern	void	_av_commit(),
			_commit_ea(),		_commit_ea¹(),	//"_commit_ea¹" is a temporary transitional variant meant to replace "_commit_ea()"
			_sv_commit_1x(),	_sv_commit_1x_ea(),
			_sv_commit_nx(),	_sv_commit_nx_ea(),
			_print_mx(		unsigned char mx_max, short ixº, short izΩ ),
			_print_mx_hex(	unsigned char mx_max, short ixº, short izΩ ),
			printAvDBUG(),
			_init_mx(),
			__init_mx(),
			deIce_vEI(), deIce_vKE(), deIce_vKI(), deIce_vKEI(), deIce_vKEI2(),	deIce_vKEI_ea¹( struct EaCx¹ *ea ),
			reIce_uO(	ui16 u, ui16 v ),
			reIce_uOx(	ui16 u, ui16 v ),
			print_rvAv();
#define	$deIce_vKEI( $ea )	deIce_vKEI();
extern SV *	toHex();

extern AV	*	avDBUG;	
extern AV	*	avRdx;		extern bool	bal_iC;
extern AV	*	avICE;		extern SSize_t 	iC,	iCª,		iCO, zC, zzC, nC, rel_iC;
extern AV	*	avArg;		extern long long int	a, za; 					//	a list of integer value[s] to operate on.
extern SV	**	Aº,
			**	src,
			**	dst,
			*	svA,					/*	general purpose scratch SV								*/
			*	svΩ, 				/*	SV containing right-hand cube data	(upper fragment)		*/
			*	sv,					/*	SV containing pre-commit cube data	(original pre-op cube)	*/
			*	sv0;					/*	SV containing left-hand cube data		(lower fragment)		*/
extern char	*	lightning,
				aString[],
				exit_code;

//#ifdef DEBUG_SvCOMMIT_ARCH
	extern int ixª_overflow_peak;
	extern int izª_overflow_peak;
//#endif
#if defined( DEBUG_ACCESS_L0 ) || defined (DEBUG_ACCESS_L1 ) || defined( DEBUG_ACCESS_L2X )
extern unsigned long long int		ƒloc;
#endif
extern STRLEN	cS, CS, CSΩ, oC;

extern char		iqZ;
extern ui08	*	cube,				/*	unsigned char * cube data (of index iC )					*/
			*	cubeΩ,				/*	unsigned char * cube data (of index iC -1)					*/
			*	cube¹,
				nube[16],				/*	null cube / new cube									*/
				*pk,		*pq,		*pΩ,
			/*	*pkz,	*/		*pqz,
			/*	*pk_,	*/		*p_,	
			/*	*pkx,			*pqx,	*/
				q, q0, q1,		/*	q-field lengths, used generically	*/
				buf[];

extern ui64	hi, lo, hit, miss;


extern short 		 	u, v, w,				/*	matrix indeces		iterate		the modification range		in	matrix { A[], B[], E[], L[] }	*/
	ixº,	/*	ix¹,	ixⁿ,	ix²,		ixΩ,	*/		/*	matrix indeces		mark in		fragment boundaries		in	matrix { A[], B[], E[], L[] }	*/
		/*	iz¹,	izⁿ,	iz²,*/	izΩ,			/*	matrix indeces		mark out		fragment boundaries		in	matrix { A[], B[], E[], L[] }	*/
/*			^localized to:	(void) _sv_commit_1x()
						(void) _sv_commit_nx()	*/

					ixª, izª,		 			/*	matrix indeces		mark in/out	the Modification range		in	matrix { A[], B[], E[], L[] }	*/
					inª,	/*	izª+1		*/	/*	matrix index			high-bounds	the Modification range		in	matrix { A[], B[], E[], L[] }	*/
					ixH;	/*	inª+n_del		*/	/*	matrix index			marks in		the High-passthrough range	in	matrix { A[], B[], E[], L[] }	
												for inclusion-based methods, izª is always ixH -1.
												for exclusion-based methods, izª can be less than that, as cycla in-between are dropped.			*/
extern char unsigned	q,	q0,	q1;		/*	q-field lengths			total		the q-data length			of any given cyclum			*/
extern char	ic, 				/*	cyclum index			iterates		the read position			in	char *	cube			*/
		/*	icª,*/ icO,			/*	cyclum indeces		mark in/out	the Modification range		in	char *	cube			*/
			zc,	zcΩ;		/*	final cycla indeces		represent	the number of cycla		in	char *	cube / cubeΩ		*/
extern short	oc;/* izΩ;*/		/*	vector map markers	align		char *cube boundaries		with	matrix { A[], B[], E[], L[] }	*/

extern ui64	A[	5632 ],			/* relative coord.s	which define	each negative cyclum phase	in	matrix { A[], B[], E[], L[] }	*/
			B[	5632 ],			/* relative coord.s	which define	each positive cyclum phase	in	matrix { A[], B[], E[], L[] }	*/
			E[	5632 ];			/* "Edge" values	which bound	the absolute coordinates	in	matrix { A[], B[], E[], L[] }	*/
extern ui08 	I[	5632 ],			/* cycla indeces	which align	pre/post op keybytes		in	char *	cube			*/
			K[	5632 ],			/* header codes	which encode	variable q-data layout		in	char *	cube			*/
			L[	5632 ],			/* q-data lengths	which define	each read increment		in	char *	cube			*/
			RW[	5632 ];			/* read/write status enumerator			*/
extern ui16	O[	5632 ],			/* q-data offsets	which mark	each read position			in	char *	cube			*/
			Oª[	5632 ];			/* q-data offsets	which mark	each write position			in	char *	cube			*/
extern struct	EaCx¹ Cx[ 24 ];

extern ui64	Ac, Bc, Ec, E_;
extern ui08	Lc;
//  the "reflow schedule" matrix
extern SV	*	rSeq_SV[	10240 ]; 			// temporary holding of SV* cubes pending insertion into AV* avICE
extern SSize_t 	rSeqiSV[	5632	], iSV,	// source index of rSeq_SV 				(for each control point)
				rSeqSrc[	5632	],		// source index						(for each control point)
				rSeqDst[	5632	],		// destination index						(for each control point)
				rSeqIns[	5632	],		// the number of trailing SVs to insert		(for each control point)
				rSeqCut[	5632	],		// the number of leading SVs to remove 	(for each control point)
				rel_zC, 	dsc,  asc, /*zsc, juke, pmo,*/
				step_iC;					// running control point iterator

