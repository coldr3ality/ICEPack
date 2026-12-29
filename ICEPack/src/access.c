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
#include "access.h"
#include "EaCx.h"
char *	opStat[]=	{"null",	"del",	"ok",	"mod",	"new"	};

bool trace=0;
extern	void	_av_commit(),		_av_commit_ea(		struct EaCx¹ *ea),
			_sv_commit_1x(),	_sv_commit_1x_ea(	struct EaCx¹ *ea),
			_sv_commit_nx(),	_sv_commit_nx_ea(	struct EaCx¹ *ea),
			printAvDBUG(),
			_print_mx( unsigned char mx_max, short ixº, short izΩ );


//	camelCase				JavaScript, Java
//	snake_case				Python, Ruby, C/C++ standard libraries
//	SCREAMING_SNAKE_CASE	Constants in C, Java, JavaScript
//	kebab-case				URLs, some JavaScript frameworks
//	PascalCase				C#, Java (for class names)
//	flatcase					HTML elements and attributes

/*	THE (3) LEVELS Of DEBUG:
	L1:	audit nominal activity
	L2:	audit nominal activity (more verbosely)
	L3:	silently check integrity, reporting only errors
	*/

/*	ICEPack::RELiC—	Regressive Exponent Laminar Index Counter (RELiC) over Inversion Cycle Encoding (ICE)
	this jam is real																				*/

/*	OBJECTIVE
	To implement a session ID generator that is non-deterministic, non-repeating, and operates ad-hoc
	on all edge devices while maintaining one coherent mapping without a specialized core network.
	There are entropy sources as usual, but instead of piping this directly into a Session ID generator,
	use it to select the "nth" free ID in an ICEPack instance, conserving namespace locally; then,
	implement periodic redistribution of available namespace service-wide, without degrading entropy,
	randomly drawing large sets of nth IDs for each edge server and periodically throwing them back 
	into the pool and drawing a new set.
	In this way, edge servers can unilaterally assign system-wide Session IDs on an event-driven basis,
	with no core negotiation needed, with guaranteed ID collission protection.  Not only does this free us
	to rate the appropriate namespace depth precisely, it also frees us to implement Forward Secrecy—
	i.e., perpetual renewal of active Session-IDs. 

	OBJECT CLASS
	ICEPack manipulates QWORD-sized truth vectors designed to be used as inside-out UUID tables.
	These truth vectors provide a hash-like interface to a 64-bit namespace, 18 quintillion flag bits,
	though the absolute minimum compression ratio of 3:1 is to be expected for highly entropic data.
	This space is fragmented as a searchable array and compressed using a sort of run length encoding—
	Inversion Cycle RLE, or just Inversion Cycle Encoding (ICE).

	ENCODING
	ICE encoding is a compressed bitvector format, where access to nearest adjacent set/unset bit
	scales in constant O(1) time, ideal for allocation within highly entropic inside-out UUID tables.
	Like RLE, ICE compresses repeating values as run lengths, but it stores no values explicitly—
	alternating true-false run lengths implicitly store value as evenness/oddness, or "half-cycle phase".
	Compression peaks with namespace density, storing tightly-packed run length pairs as single bytes.

	ACCESS MODALITY
	ICEPack implements a hash-like interface while ICEPack::E extends it with "dynamic enumeration".
	Dynamic enumeration enables a novel access modality where keys can be selected using ranges,
	from both the existent/allocated and nonexistent/free namespace.  This is powerful.

	In both use cases, a full suite of accessor methods enable manipulation by range, mask, sorted list,
	or object comparison, as well as basic scalar arguments.

	TIME COMPLEXITY
	When using just the base class (without dynamic enumeration), time and size scale hyperbolically.
	When using the extended class, a small additional overlaying structure scales semi-logarithmically.

	ICE CUBES
	To promote the integrity of the encoding across mutations, ICE compresses pairs of true-false runs
	and mediates computational complexity to access and mutate these entries with fragmentation.
	Encoded data is balanced over a series of variable segments (16 to 144 bytes in length) which 
	are sorted into a searchable AV* array.
	
	DYNAMIC ENUMERATION
	Any sparse array compression technique which omits nulls makes the obvious unfortunate tradeoff
	of recovering space while sacrificing the implicit identity of the element index— 
	the most characteristic property of arrays.

	The solution applied here is to regressively quantize the truth vector as a modulus gradient,
	storing summative modulus values in the freed up allocation space for each quantized unit key, 
	which are atomically updated by setters during mutation, and efficiently summed by getters 
	to compute the sort order of sparse keys on demand.

	So, to reiterate:
		> Trivial access to lowest / highest / nearest sparse index in O(1) time
		> Hash-like sparsity with array-like sorting effectively works like a range operator for keys
		> Basically redefines the Perl idiom "Everything Is A Number"

	*/

/*	ARCHITECTURE

	ICE encodes a pair of unsigned quads in a variable width format that occupies from 1 to 17 bytes in length (q).

	When there is ample free space following the target field, we can write these values using simplex assignments,
	but when we get within (3) bytes of the field boundary, there is a risk of accidentally clobbering several bytes past the end in this way.
	Depending on q, we may have to break the operation up into (2) or (3) assignments, using right-bitshift and casts.

	The dichotomy of a RELiC object is a 2D AV* array of SV* "cubes", where:

	>	Each SV* "cube" is labeled by an "Edge" value which represents the upper limit for the range of sorted keys contained within.
	>	Each SV* "cube" can vary in length from (16..144) bytes, containing up to (8) flag inversion boundary pairs known as "cycla".
	>	Each "cyclum" can vary in length from (1..17) byte[s], using a single "keybyte" to define a pair of ULLs (A, B) as variable fields.
		>	If either A or B is less-than 8, its value is stored in the keybyte and its variable field is omitted;
		>	If both A and B are less-than 8, their values are both stored in the keybyte for maximum compression at full NS saturation.

	>	Cycla chain together to form a vector path which stores the exzations of the NS as alternating ranges of un/defined keys.

	That last point is arguably the most significant, because IC-RLE encoding used in this way exhibits hyperbolic time complexity—
	the nearest approach to the asymptote occurs at around 60% capacity, after which point time drops back down to the initial value.
	This behavior is due to parametric representation, where memory is consumed more by sparsity than logical content.
	ICE encoding is leveraged to maximize compression in the saturation state by compressing the smallest (A, B) pairs into a single byte.
	At this granular level, this is the most probable case when data is highly entropic and saturation reaches an equilibrium state.

	*/

/*	NOTES
	We have a library of switch statements to cast exact byte lengths of data into confined spaces.
	It is not always necessary to use such precision— most of the time, there is ample space ahead, but in order to prevent overrun,
	casting must be handled intelligently in certain cases (particulary for variable-field-length: 5, within (3) bytes of the high boundary).
	These switches write to variable-length fields in the fewest statements possible given the allowable tolerance / boundary clearance.
	They are generated by the perl scripts in the "srcgen" directory, namely:

		> gen_c_for__lluiCASTa.pl
		> gen_c_for__lluiCASTab.pl
		> gen_c_for__lluiCASTabc.pl		*unused
		> gen_c_for__lluiCASTabcd.pl		*unused
		> gen_c_for__lluiCASThab.pl
		> gen_c_for__SwCASE_AB2IC_t[0123].h.pl	*the numbers 0, 1, 2, and 3 are tolerance ratings for allowable bytes of overrun.
		> gen_c_for__SwCASE_IC2AB.h.pl
		> gen_c_for__SwCASE_IC2ABQ_R2L.h.pl

	E.g.:
	In order to copy an unsigned LLU into a field fit for the significant bytes only, it will require one of the following combinations of casts:
	
		> a single assignment cast as a char, short, long, or long long			(1, 2, 4, or 8 bytes)
		> two assignments cast as:	(short) x;	(char) x>>16;				(3 bytes)
								(long) x;	(char) x>>32;				(5 bytes)
								(long) x;	(short) x>>32;				(6 bytes)
		> three assignments cast as:	(long) x;	(short) x>>32;	(char) x>>48;	(7 bytes)


	THREE PHASES OF NAMESPACE DEPLETION
	Expansion:	while the namespace is mostly free,	entropic inclusions tend to fragment cycla,	complexifying the graph.
	Saturation: 	while the namespace is about 60/40,	entropic inclusions hold static pressure;		complexity plateaus.
	Compaction: 	while the namespace is mostly used,	entropic inclusions tend to consolidate cycla,	simplifying the graph.

	*/

		HV	*	hvICE,
			*	hvArg,
			*	hvOut;
		AV	*	avOut,
			*	avDBUG;	long long int	zd;
		AV	*	avRdx;		bool			bal_iC;
		AV	*	avICE;		SSize_t 		iC, iCª, iCO, iCx, zC, zzC, nC;  	//	iC is the index of the current cube.  zC is the array index of the ending cube.
		AV	*	avICE_;		long long int	zCs=-1;
		AV	*	avArg;		long long int	a, za; 					//	a list of integer value[s] to operate on.
		SV	*	rvOut,				/*	arrayref to AV* avOut									*/
			*	rvArg,				/*	arrayref to AV* avArg									*/
			*	rvICE,				/*	arrayref to AV* avICE									*/
			*	rvICE_;				/*	arrayref to AV* avICE_									*/

SV			**	src,
			**	dst,
			**	Aº,
			
			*	svA,					/*	general purpose scratch SV								*/
			*	svLbf,				/*	lower cube fragment									*/
			*	svΩ,	 				/*	SV containing right-hand cube data	(upper fragment)		*/
			*	sv,					/*	SV containing pre-commit cube data	(original pre-op cube)	*/
			*	sv0;					/*	SV containing left-hand cube data		(lower fragment)		*/
ui08			*	cube	=NULL,		/*	unsigned char * cube data (of index iC )					*/
			*	cubeΩ	=NULL,		/*	unsigned char * cube data (of index iC -1)					*/
			*	cube¹;
char			*	lightning = "\n!! !  !   !    !     !      !       !        !         !          !           !            !             !              !               !                !\n",
				aString[8448],
				exit_code=0,
			*	ps;

STRLEN			cS, CS, CSΩ, oC;
char	iqZ;
ui08				*pk,			*pq,		*pΩ,
			/*	*pkz,		*pqz,	*/
			/*	*pk_,	*/	*p_,	
			/*	*pkx,		*pqx,	*/
				buf[	8 	+8	+8*16	+1	+15 ];	/*	buffers the output of ICE() and its variants
/*	CUBE STRUCT:	^	^	^		^	^ overflow padding (to survive an overshot "long long" cast)
					|	|	|		NULL byte
					|	|	up to 128 bytes of variable "q-data"
					|	"Edge" is the cube's search key.  It signifies the upper boundary of encoded keys within the cube.
					keybyte area stores up to (8) keybytes, which define variable "q-data" geometry for up to (8) inversion run cycla.
					*/
/*			"nube" is used to initialize an empty cube, or as a global null value to set pointers to directly.			*/
ui08			nube[	16]={	0x00,	0x00,	0x00,	0x00,	0x00,	0x00,	0x00,	0x00,		/* no content					*/
							0x00,	0x00,	0x00,	0x00,	0x00,	0x00,	0x00,	0x00	};	/* Edge:		0				*/

ui64			i, hi, lo, n, N, o, s;		/*	global scratch variables used in private contexts									*/
ui64			x, y, z,				/*	common arguments														*/
			skip, hit, miss, max;	/*	the number of misses or collissions counted as a method processes arguments  		*/

//in general, a variable preceded by an underscore is vigilantly kept up-to-date, so to represent a value in a post-op state.
//matrix indeces will not be negative
/*							____	object_________________	verb_________	subject_____________________	preposition______________________	*/
short		oc;	/*izΩ;*/			/*	vector map markers	align		char *cube boundaries		with	matrix { A[], B[], E[], L[] }	*/
short 		 u, v, w,			/*	vector map selectors	target		operational modifications	in	matrix { A[], B[], E[], L[] }	*/

	ixº,	/*	ix¹, ixⁿ, ix², ixΩ, */	/*	matrix indeces		mark in		fragment boundaries		in	matrix { A[], B[], E[], L[] }	*/
/*	izº,		iz¹, izⁿ, iz²,*/ izΩ,	/*	matrix indeces		mark out		fragment boundaries		in	matrix { A[], B[], E[], L[] }	*/
/*			^localized to:	(void) _sv_commit_1x()
						(void) _sv_commit_nx()	*/

	ixª, izª,		 			/*	matrix indeces		mark in/out	the Modification range		in	matrix { A[], B[], E[], L[] }	*/
	inª,	/*	izª+1	*/		/*	matrix index			high-bounds	the Modification range		in	matrix { A[], B[], E[], L[] }	*/
	ixH;	/*	inª+n_del	*/		/*	matrix index			marks in		the High-passthrough range	in	matrix { A[], B[], E[], L[] }	
								for inclusion-based methods, izª is always ixH -1.
								for exclusion-based methods, izª can be less than that, as cycla in-between are dropped.			*/

char unsigned	q,	q0,	q1;		/*	q-field lengths			total		the q-data length			of any given cyclum			*/
char			ic, 				/*	cyclum index			iterates		the read position			in	char *	cube			*/
		/*	icª, 	localized in _sv_commit_1x() and _sv_commit_nx()	*/
			icO,				/*	cycla index			marks out	the modification range		in	char *	cube			*/
			zc,	zcΩ;		/*	final cycla indeces		represent	the number of cycla		in	char *	cube / cubeΩ		*/

AV			*avOut;
SV			*svOp;
svtype		svt;
long long int	displacement, d, D;

/*			THE MATRIX			*/
ui64			A[	5632 ],			/* relative coord's	which define	each negative cyclum phase	in	matrix { A[], B[], E[], L[] }		*/
			B[	5632 ],			/* relative coord's	which define	each positive cyclum phase	in	matrix { A[], B[], E[], L[] }		*/
			E[	5632 ];			/* "Edge" values	which bound	the absolute coordinates	in	matrix { A[], B[], E[], L[] }		*/
ui08 		I[	5632 ],			/* cycla indeces	which align	pre/post op keybytes		in	char *	cube			*/
			K[	5632 ],			/* header codes	which encode	variable q-data layout		in	char *	cube			*/
			L[	5632 ],			/* q-data lengths	which define	each read increment		in	char *	cube			*/
			RW[	5632 ];			/* read/write status enumerator			*/
ui16			O[	5632 ],			/* q-data offsets	which mark	each read position			in	char *	cube			*/
			Oª[	5632 ];			/* q-data offsets	which mark	each write position			in	char *	cube			*/
#define CxENTRY( $id) {	.id=$id,				\
					.uº	=	$id<<8, 		\
					.vº 	=(	$id<<8 )+1,	\
					.wº	=(	$id<<8 )+2,	\
					.tº	=(	$id<<8 )+255,	.loc = init	}
struct EaCx¹	Cx[	24	]={
	CxENTRY( 000	), CxENTRY( 001	), CxENTRY( 002	), CxENTRY( 003	), CxENTRY( 004	), CxENTRY( 005	), CxENTRY( 006	), CxENTRY( 007	),
	CxENTRY( 010	), CxENTRY( 011	), CxENTRY( 012	), CxENTRY( 013	), CxENTRY( 014	), CxENTRY( 015	), CxENTRY( 016	), CxENTRY( 017	),
	CxENTRY( 020	), CxENTRY( 021	), CxENTRY( 022	), CxENTRY( 023	), CxENTRY( 024	), CxENTRY( 025	), CxENTRY( 026	), CxENTRY( 027	)
	};


ui64	Ac, Bc, Ec, E_;
ui08	Lc;

/*	Shared context with AvPOST(...), AvCUT1B4(...) & AvCUT_B4(...) defined in AvSEQ.h,  and _av_commit() defined in _av_commit.c:	*/

	SV		*	rSeq_SV[	10240 ];	//	temporary holding of SV* fragments pending av_commit()
	SSize_t 		rSeqiSV[	5632 ],	//	source rSeq_SV index 			
				rSeqIns[	5632 ],	//	number of SVs to insert			
				rSeqCut[	5632 ],	//	number of leading SVs to remove
				rSeqSrc[	5632 ],	//	source index						
				rSeqDst[	5632 ],	//	destination index
				iSV,				//	operating length of rSeq_SV during scheduling period; informs rSeqiSV[dsc] value on AvPOST()
						dsc,		//	operating length of the remining (5) arrays simultaneously; also an iterator in av_commit()
				rel_iC,			/*	relative difference in active cube index since control index of current step was initialized
									—This is especially used by AvPOST(...); AvCUT1B4[2](...) to compute running dest. indeces.	*/
				step_iC =	0;		//	running destination index counter
				/*,	local to (void) _av_commit():
						asc,		//	step iterator, ascending
						zsc,		//	ending step
						juke,	//	step run length of reactive iteration reversal from descending to ascending order
						pmo	/*	[p]eristaltic [mo]ve run length (formerly jmp for "jump", which was an oversimplified )
									—"peristaltic move" refers to reflow / compaction or expansion of subsequent indeces.	*/

//#ifdef DEBUG_SvCOMMIT_ARCH
	int izª_overflow_peak;
	int ixª_overflow_peak;
//#endif
#if defined( DEBUG_ACCESS_L0 ) || defined (DEBUG_ACCESS_L0X )
ui64 ops=0;
#endif
void __init_mx(){
	++izΩ;
	}

void _init_mx(){		/*	totally zero-out buffer matrix to improve clarity of debug info	*/
	short	x=izΩ+4;//	ixº=oc=0; izΩ=-1;
//	u= v= w= izª =0;	ixª=0xFFF;
	do{	RW[x]=0;
		A[	x ]=	B[	x]=	E[x]=	0;
		K[	x ]=	L[	x]=	I[x]=		0;
		O[	x ]=	Oª[	x]=	0;
		} while( --x != -1 );
	}
void _icepack_init(){	/*	printf("—vUry cold\n\n");	*/
#if	defined( DEBUG )
	avDBUG=newAV();
	printf("\n	Debug options are set.  From perl, call \"getAvDBUG()\" or \"printAvDBUG()\" to access audit data.\n", __FILE__);
#endif
#if defined(DEBUG_SvCOMMIT_L1)
	printf("\r	DEBUG_SvCOMMIT_L1 is defined in %s:	auditing nominal activity within _sv_commit_1x and _sv_commit_nx()\n", __FILE__);
#endif
#if defined(DEBUG_SvCOMMIT_L2)
	printf("\r	DEBUG_SvCOMMIT_L2 is defined in %s:	auditing verbose activity within _sv_commit_1x and _sv_commit_nx()\n", __FILE__);
#endif
#if defined(DEBUG_SvCOMMIT_L3)
	printf("\r	DEBUG_SvCOMMIT_L3 is defined in %s:	checking integrity within _sv_commit_1x and _sv_commit_nx()\n", __FILE__);
#endif
#if defined(DEBUG_AvCOMMIT_L1)
	printf("\r	DEBUG_AvCOMMIT_L1 is defined in %s:	auditing nominal activity within _av_commit(), AvPOST and AvCUT1B4\n", __FILE__);
#endif
#if defined(DEBUG_AvCOMMIT_L2)
	printf("\r	DEBUG_AvCOMMIT_L2 is defined in %s:	auditing verbose activity within _av_commit() \n", __FILE__);
#endif
#if defined(DEBUG_AvCOMMIT_L3)
	printf("\r	DEBUG_AvCOMMIT_L3 is defined in %s:	checking integrity within _av_commit()\n", __FILE__);
#endif
#if defined(DEBUG_ACCESS_L1)
	printf("\r	DEBUG_ACCESS_L1 is defined in %s:	auditing nominal activity within accessor methods.\n", __FILE__);
#endif
#if defined(DEBUG_ACCESS_L2)
	printf("\r	DEBUG_ACCESS_L2 is defined in %s:	auditing verbose activity within accessor methods.\n", __FILE__);
#endif
#if defined(DEBUG_ACCESS_L3)
	printf("\r	DEBUG_ACCESS_L3 is defined in %s:	checking integrity within accessor methods.\n", __FILE__);
#endif
#ifdef DEBUG_SvCOMMIT_ARCH
	printf("\r	DEBUG_SvCOMMIT_ARCH is defined in %s:	checking architectural integrity within _sv_commit_*x().\n", __FILE__);
	ixª_overflow_peak = izª_overflow_peak = 0;
#endif
	hvICE		= gv_stashpv(	"ICEPack",			0);
	avOut		= get_av(		"ICEPack::avOut",		GV_ADD);
	A[	256 ]=255;
	B[	256 ]=255;
	O[	256 ]=16;
	Oª[	256 ]= 0;
	L[	256 ]= 0;

	u=v=w=255;
	int x;
	for( x=0; x<64; ++x){
		*( (ui64*) K		+x )= 0;
		*( (ui64*) RW		+x )=null;
		*( (ui64*) rSeqiSV	+x )=-1;
		*( (ui64*) rSeqIns	+x )=0;
		*( (ui64*) rSeqCut	+x )=0;
		*( (ui64*) rSeqSrc 	+x )=0;
		*( (ui64*) rSeqDst	+x )=0;
		}
	for( x=0; x<4096; ++x){
		rSeq_SV[ x ]=NULL;
	}	}

void deIce_vEI(){	DeICE_vEI(	u, v );	}
void deIce_vKE(){	DeICE_vKE(	u, v );	}
//void deIce_vKI(){	DeICE_vKI(	u, v );	}
void deIce_vKEI(){		DeICE_vKEI(	u, v );	}
void deIce_vKEI_ea¹( struct EaCx¹ *ea ){
	#include "EaCx_def_alias.h"
	DeICE_vKEI(	u, v );
	#include "EaCx_undef_alias.h"
	}
void reIce_uO(	ui16 u, ui16 v)	{	ReICEuO(	u, v );	}
void reIce_uOx(	ui16 u, ui16 v)	{	ReICEuOx(	u, v );	}

void	_commit_ea(	struct EaCx *ea ){	ui64 x;//for debugging
	switch( ea->loc ){
	_exo:	case 0:	ea->loc=init;									//	O[ v	]=oC+CS-16;			ReICEuOx( u, v );
					if( bal_iC && iCª< iC )			_sv_commit_nx();
					else							_sv_commit_1x();	ixª=0xFFF;
					if( dsc || rSeqIns[0] || rSeqCut[0] )	_av_commit();
	_init:	case 1:/*	ea->loc==0; nothing to commit	*/													RT	return;
	_inter:	case 2:	ea->loc=init;									++iC;	ReICEΩz;		GSv	goto	_sv_commit;
	_epi:	case 3:	ea->loc=init;					O[ v	]=oC+CS-16;			ReICEuOx( u, v );
					MkOutZ(0);					Oª[ v+1	]=Oª[ v ]+L[ v ];
		//	_print_mx(izΩ+4, inª, ixH );
					if( bal_iC && iCª< iC )			_sv_commit_nx();
					else							_sv_commit_1x();	ixª=0xFFF;
					if( dsc || rSeqIns[0] || rSeqCut[0] )	_av_commit( );										RT	return;
	_intra:	case 4:	ea->loc=init;
	_sv_commit:		SvCOMMIT;
					if( dsc || rSeqIns[0] || rSeqCut[0] )	_av_commit();
	} RT	}

void	_commit_ea¹(	struct EaCx¹ *ea ){	ui64 x;//for debugging
	#include "EaCx_def_alias.h"
	switch( ea->loc ){
	_exo:	case 0:	ea->loc=init;									//	O[ v	]=oC+CS-16;			ReICEuOx( u, v );
					if( bal_iC && iCª< iC )			_sv_commit_nx_ea( ea);
					else							_sv_commit_1x_ea( ea);	ixª=0xFFF;
					if( dsc || rSeqIns[0] || rSeqCut[0] )	_av_commit_ea( ea);
	_init:	case 1:/*	ea->loc==0; nothing to commit	*/													RT	return;
	_inter:	case 2:	ea->loc=init;									++iC;	ReICEΩz;		GSv	goto	_sv_commit;
	_epi:	case 3:	ea->loc=init;					O[ v	]=oC+CS-16;			ReICEuOx( u, v );
					MkOutZ(0);					Oª[ v+1	]=Oª[ v ]+L[ v ];
		//	_print_mx(izΩ+4, inª, ixH );
					if( bal_iC && iCª< iC )			_sv_commit_nx_ea( ea);
					else							_sv_commit_1x_ea( ea);	ixª=0xFFF;
					if( dsc || rSeqIns[0] || rSeqCut[0] )	_av_commit_ea( ea);									RT	return;
	_intra:	case 4:	ea->loc=init;
	_sv_commit:		SvCOMMIT¹( ea );
					if( dsc || rSeqIns[0] || rSeqCut[0] )	_av_commit_ea( ea);
			}RT
	#include "EaCx_undef_alias.h"
	}


//	soundcloud.com/byproduct/asteroiddance_final
//	music.youtube.com/playlist?list=PLW-SI8dXPY9PCKS_Fr7yJ0bdak0S5RwOR

#define HV_STORE( x$$, ma$k )		Lk	= sprintf( key, "%01llX", x$$ );	\
	x__	=	x &	ma$k;				svV = newSVuv( x__ );		\
	src	=	hv_store( hvOut, key,	Lk,	svV, 0 );

#define HV_STORE0( x$$ )			Lk	= sprintf( key, "%01llX", x$$ );	\
									svV = newSVuv( 0 );		\
	src	=	hv_store( hvOut, key,	Lk,	svV, 0 );

void _toHash0x7F(){				hvOut = newHV();
	SV	**	Aº  =	AvARRAY(  	avICE ),
		**	src,
		*	sv³,
		*	svV;
	STRLEN	CS, Lk;
	char			ic, zc;
	char unsigned	key[ 24 ],	div,
		*	cube,
		*	pq,		Lc;
	ui64		Ac, Bc, Ec,
			x, x00º, x00¹, x00², x00ⁿ, x__,
		iC=0,		zC  = AvFILLp( avICE );					if( zC==-1 )		return;
		;												sv³ = *Aº;
	_init	:							cube = SvPVbyte_nolen(	sv³ );
		;			zc = zcOf(		cube );
		;			pq	= 			cube +16;
	if(				zc !=-1 ){
			;				deICE(	cube[ 0 ], x, Bc, Lc );
			;				Ec	=	x +Bc;
			;				x00º =	x	&0xFFFFFFFFFFFFFF80;		HV_STORE(	x00º, 0x7F );
			if(Bc >1)	{		x00ⁿ =(Ec-1)	&0xFFFFFFFFFFFFFF80;	/*	^first key is never a repeat	*/
					if(		x00º !=	x00ⁿ ){	do{	x00º+=0x80;		HV_STORE0(	x00º ); } while( x00º!=x00ⁿ );				}
					}						/*	^each aligned prefix field within x..Ec-1 also represents a unique key w/ value 0.	*/
			if(	0 !=	zc ){	ic=1;											goto	_finish_initial_cube_in_2nd_loop;	}
		/*	else, fallthrough.  Next loop initializes next cube.	*/ 
			}
	else if(	++	iC<=	zC 		){							sv³ = *( Aº + iC);	goto	_init;						}
	else																	return;

/*	Only the first occurrence of each key ( x &0xFFFFFFFFFFFFFF80) holds the true serialized value (x & 0x7F ).	*/
/*	The second loop discriminates this.															*/

	for(	++iC;	iC<= zC;  ++iC	){							sv³ = *( Aº +iC );
		;							cube = SvPVbyte_nolen(	sv³ );
		;			zc	= zcOf(		cube );
		;			pq	= 			cube +16;
		for(	ic=0; ic<=	zc; ++ic ){														_finish_initial_cube_in_2nd_loop:
			;				deICE(	cube[ ic ], Ac, Bc, Lc );
			;						x =Ec +Ac;	
			;				Ec	=	x +Bc;
			;				x00¹ =	x	&0xFFFFFFFFFFFFFF80;
			if(Bc >1){			x00ⁿ =(Ec-1)	&0xFFFFFFFFFFFFFF80;
				if(			x00¹<	x00º ){
					if(		x00º<	x00ⁿ ){	do{	x00º+=0x80;		HV_STORE0(	x00º ); } while( x00º!=x00ⁿ );				}
				}else{
					if(		x00¹!=	x00º ){						HV_STORE(	x00¹, 0x7F );							}
					if(		x00¹<	x00ⁿ ){	do{	x00¹+=0x80;		HV_STORE0(	x00¹ ); } while( x00¹!=x00ⁿ );	x00º=x00ⁿ;	}
					else																				x00º=x00¹;
				}	}
			else if(	x00º!=	x00¹ ){								HV_STORE(	x00¹, 0x7F );				x00º=x00¹;	}
	}	}	}

void _toHash0x7(){ 				hvOut = newHV();
	SV	**	Aº  =	AvARRAY(  	avICE ),
		**	src,
		*	sv³,
		*	svV;
	STRLEN	CS, Lk;
	char			ic, zc;
	char unsigned	key[ 24 ],	div,
		*	cube,
		*	pq,		Lc;
	ui64		Ac, Bc, Ec,
			x, x00º, x00¹, x00², x00ⁿ, x__,
		iC=0,		zC  = AvFILLp( avICE );					if( zC==-1 )		return;
		;												sv³ = *Aº;
	_init	:							cube = SvPVbyte_nolen(	sv³ );
		;			zc = zcOf(		cube );
		;			pq	= 			cube +16;
	if(				zc !=-1 ){
			;				deICE(	cube[ 0 ], x, Bc, Lc );
			;				Ec	=	x +Bc;
			;				x00º =	x	&0xFFFFFFFFFFFFFFF8;		HV_STORE(	x00º, 0x7 );
			if(Bc >1)	{		x00ⁿ =(Ec-1)	&0xFFFFFFFFFFFFFFF8;	/*	^first key is never a repeat	*/
					if(		x00º !=	x00ⁿ ){	do{	x00º+=0x8;		HV_STORE0(	x00º ); } while( x00º!=x00ⁿ );				}
					}						/*	^each aligned prefix field within x..Ec-1 also represents a unique key w/ value 0.	*/
			if(	0 !=	zc ){	ic=1;											goto	_finish_initial_cube_in_2nd_loop;	}
		/*	else, fallthrough.  Next loop initializes next cube.	*/ 
			}
	else if(	++	iC<=	zC 		){							sv³ = *( Aº + iC);	goto	_init;						}
	else																	return;

/*	Only the first occurrence of each key ( x &0xFFFFFFFFFFFFFF80) holds the true serialized value (x & 0x7F ).	*/
/*	The second loop discriminates this.															*/

	for(	++iC;	iC<= zC;  ++iC	){							sv³ = *( Aº +iC );
		;							cube = SvPVbyte_nolen(	sv³ );
		;			zc	= zcOf(		cube );
		;			pq	= 			cube +16;
		for(	ic=0; ic<=	zc; ++ic ){														_finish_initial_cube_in_2nd_loop:
			;				deICE(	cube[ ic ], Ac, Bc, Lc );
			;						x =Ec +Ac;	
			;				Ec	=	x +Bc;
			;				x00¹ =	x	&0xFFFFFFFFFFFFFFF8;
			if(Bc >1){			x00ⁿ =(Ec-1)	&0xFFFFFFFFFFFFFFF8;
				if(			x00¹<	x00º ){
					if(		x00º<	x00ⁿ ){	do{	x00º+=0x8;		HV_STORE0(	x00º ); } while( x00º!=x00ⁿ );				}
				}else{
					if(		x00¹!=	x00º ){						HV_STORE(	x00¹, 0x7 ); 							}
					if(		x00¹<	x00ⁿ ){	do{	x00¹+=0x8;		HV_STORE0(	x00¹ ); } while( x00¹!=x00ⁿ );	x00º=x00ⁿ;	}
					else																				x00º=x00¹;
				}	}
			else if(	x00º!=	x00¹ ){								HV_STORE(	x00¹, 0x7 );				x00º=x00¹;	}
	}	}	}




void _keys0x7F(){
	ui64			Ac, Bc, Ec=0,	i=0,
				x, x00º, x00¹, x00², x7F, x__, _0;
	char			ic, zc;
	char unsigned	
			*	cube,
			*	pq;
	SV		**	Aº  =	AvARRAY(  	avICE ),
			*	sv³,
			*	svX;
	STRLEN		CS, s;

	long long int	iC, zC  =	AvFILLp(  	avICE );	if( zC==-1 ) return;
	;	;	iC=0;									sv³ = *( Aº +iC );
		;	ic=0;					cube = SvPVbyte(	sv³,  CS );
		pq=							cube +16;
		;			zc = zcOf(		cube );
			;				deICE(	cube[ ic ], Ac, Bc, Lc );
			;				x =Ec +Ac;	
			Ec			=	x +Bc;
			x00º		=	x &	0xFFFFFFFFFFFFFF80;	svX = newSVuv( x00º );
				;				av_push(	avOut,		svX );
				if( Bc >1 ){ ++	x;	
					x00² =	x &	0xFFFFFFFFFFFFFF80;
					if( x00²!=x00º)	{					svX = newSVuv( x00² );
								av_push(	avOut,		svX );
								x00º=x00²;
								}
	;				}	++ic;								    goto	_iterate;
	/*	the first value is always unique, and the most efficient way to exempt x00º from the uniqueness check
		is to unwrap the first iteration (above) of the main loop (below) without it.
	*/
	for(	;		iC<= zC;  ++iC ){						sv³ = *( Aº +iC );
		;							cube = SvPVbyte(	sv³,  CS );
		pq=							cube +16;
		;			zc = zcOf(		cube );
		for(	ic=0; ic<=	zc;	++ic ){										_iterate:
			;				deICE(	cube[ ic ], Ac, Bc, Lc );
			;				x =Ec +Ac;	
			Ec			=	x +Bc;
			x00¹ 		=	x &	0xFFFFFFFFFFFFFF80;
			if( x00¹ != x00º ){		/* prefix unique	*/	svX = newSVuv( x00¹ );
				;				av_push( avOut,		svX );
				if( Bc >1 ){ ++	x;	/* step #ic encodes more than one key, but only the 2nd is relevant to k/v deserialization. */
					x00² =	x &	0xFFFFFFFFFFFFFF80;
					if( x00²!=x00¹)	{/* prefix unique	*/	svX = newSVuv( x00² );
								av_push( avOut,		svX );
								x00º=x00²;
					}else		x00º=x00¹;
				}else			x00º=x00¹;			
	}	}	}	}

void	_toHash(){					hvOut = newHV();
	ui64			x, Ac, Bc, Ec=0,	i=0;
	char			ic, zc;
	char unsigned	key[ 9 ];	key[8]=0;
	ui08			Lc,	bs;
			*	cube,
			*	pq;
	SV		**	Aº  =	AvARRAY(  	avICE ),
			**	src,
			*	sv³;
	STRLEN		CS, s;

	long long int	iC, zC  =	AvFILLp(  	avICE );	if( zC==-1 ) return;

	for(		iC=0; iC<= zC;  ++iC ){							sv³ = *( Aº +iC );
										cube = SvPVbyte(	sv³,  CS );
		pq=								cube +16;
						zc = zcOf(		cube );
		for(	ic=0;  ic<=	zc; ++ic ){	 deICE(	cube[ ic ], Ac, Bc, Lc );
					x =Ec +Ac;
			for( Ec =	x +Bc;  x< Ec;  ++x ){	bs = 	__builtin_clzll( x)	&0xFFFFFFFFFFFFFF00;
				*( (ui64*) key )= x;	//<< bs;
		
			src = hv_store( hvOut,	key,    	8, &PL_sv_undef, 0 );
				printf("\r...	_toHash(): cube %lld.%lld	hv_store( hvOut, \"%lld\", %d, &PL_sv_undef, 0)  returns SV** addr %llX\n", iC, ic, *( (ui64*) key), s, &**src);	

		}	}	}
	}



#ifdef EXPERIMENTAL_ENABLE
void	_filterHV(){
//	hvArg is set already
	N=hv_iterinit( hvArg );
	ui64			Ac, Bc, Ec=0,	i=0;
	char			ic, zc,
				key[ 8 ];
	ui08			Lc,
			*	cube,
			*	pq;
	SV		**	sviC0  =	AvARRAY(  	avICE ),
			*	sv³;
	STRLEN		CS, s;

	long long int	iC, zC  =	AvFILLp(  	avICE );
	printf("\r_filterHV(): avICE has %d+1 element[s]\n	hvArg has (%d) key[s]\n\n", zC, N);

	for(		iC=0; iC<= zC;  ++iC ){							sv³ = *( sviC0 +iC );
										cube = SvPVbyte(	sv³,  CS );
		pq=								cube +16;
						zc = zcOf(		cube );
		for(	ic=0;  ic<=	zc; ++ic ){	deICE(	cube[ ic ], Ac, Bc, Lc );
						*( (ui64*)  	key ) =Ec +Ac;
			for(	Ec	=	*( (ui64*)  	key ) +Bc;
						*( (ui64*)  	key )< Ec;
					++	*( (ui64*)  	key ) ){	//s =ncOf( *( (ui64*)  key ) );
				sv³= hv_delete( hvArg,	key,		8, 0 );
				if( &*sv³ ) --N;

				printf("\r...	_filterHV(): cube %lld.%lld	hv_delete( hvArg, \"%lld\", %d, 0)  returns SV addr %llX	\n", iC, ic, *( (ui64*) key), s, &*sv³ );	
		}	}	}
	printf("\r...	_filterHV() %d key[s] remain\n", N );
	}


#endif

/*
Hello, Claude!

I am writing a Perl/XS module in C called ICEPack.  I have a series of macros with a carefully articulated naming convention inspired by Latin, and occasionally I must come up with another descriptive and apt name for another edge case variant.  Currently, there are (11) of these macros, but before I ask your opinion about the newest addition, I feel I must provide some context about the program architecture, then list and explain each existing macro.


Architecture
These macros are called within my methods as an abstraction of the lower encoding/fragmentation/re-balancing layer.  Each of these macros is suffixed as "LOC" (for the latin root word LOCUS) as they each locate a given key (value of x) and position the decoder's cursor within the containing fragment (or "cube") relative to the previous key in the arguments list (which has already been decoded, operated on, and buffered, pending re-encoding of the entire batch at once, after all arguments in any one cube run have been buffered).  The macros are named to describe the shift in focus from one key to the next: if they are both in the same cube, a locator prefixed with "Co" will be called; if they are in separate but adjacent cubes, a locator prefixed with "Re" should handle that focus change.  These macro names help make the methods' source code easier to read, without detracting from the intelligibility of the algorithm.  Not only does the "LOC" suffix characterize them as a related set of procedures, but the use of Latin distinguishes them strongly from anything else in the entire library.  I chose to use Latin because it allows me to describe these unique spatial relationships as shortened compound nouns, almost to the point of sounding terse.

To give you a clear idea of what these macros handle, each setter supports batch arguments, and in order to implement re-balancing of the overall structure of compressed fragments, it is necessary to vector map any continuous run of decoded cubes (incident a straight run of keys) in order to re-distribute the keys evenly and re-encode them all at once for efficiency.  As such, another differentiating nuance is that some -LOC macros initialize the run whereas others continue it.  To further differentiate, each operation needs to modify two adjacent encode units at once (indexed in the decoding buffer as [u, v] ) which are usually both in the same cube, but are often bridging two adjacent cubes; as such, there is an intra-local as well as an inter-local context.  Furthermore, if the data points run past the end of the object, I refer to that context as epi-local, or "—EPILOC".



Current List of Macros
Here is the complete list so far, as well as brief descriptions of what they do:

ANTELOC, INTERLOC:	The former handles vector [u], and the latter handles vector [v].  Together, they handle the "inter-local" context where vector u focuses on the last encode unit of the left- ("ante-") cube, and vector v focuses on the first encode unit of the right- (technically "dextra-") cube.  If, upon entering the ANTELOC context, we encounter the end of the object, we simply do not call INTERLOC, and instead proceed to EPILOC.  INTERLOC is not called DEXTRALOC, because it does not operate independently of ANTELOC, but is rather an extension of it, upgrading the ANTELOC into an INTERLOC only after the integrity of the fragment structure has been validated.

CoANTELOC, ReINTERLOC: These do the same thing, except continuing a cube run instead of initializing one.

INTRALOC, CoINTRALOC: These initialize and continue a cube run (respectively) in the intralocal context, where both adjacent encoding units are located within the same one cube.

PRIMOLOC:			A special variant of INTRALOC just for starting a cube run at the 0th cube, where there is no preceding cube to base any relative coordinates on.

INTRALOC1up:  A minor variant of INTRALOC to handle the same locus, for when the search loop breaks one cube too low.

EPILOC, CoEPILOC:	Initialize / continue the run to the end of the last cube in the object, then branch to a whole separate internal state for appending all remaining keys.

DeEPILOC:		A variant of EPILOC which, instead of positioning the cursor at the end of the object, discards that remaining data, effectively bringing the end of the object to the cursor rather than the other way around.




*/	
//...,.....,,,........