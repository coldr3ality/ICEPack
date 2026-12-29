#include	"_ICE.h"
#include "_AvMOD.h"
enum opStat	{null,	del,		ok,		mod,	new		};
#include "EaCx.h"

#define SvTYPE_STRING(		$SvT )			$SvT< svtype_cnt? svtype_names[	$SvT ]: "UNKNOWN"
#define SvTYPE_STRING_REF(	$SvT )			$SvT< svtype_cnt? svtype_names_ref[	$SvT ]: "UNKNOWN"
//#ifdef DEBUG_SvCOMMIT_ARCH
extern int ixª_overflow_peak, izª_overflow_peak;
//#endif
extern ui64		ops;
extern HV	*	hvICE,
			*	hvArg,
			*	hvOut;
extern AV	*	avOut,
			*	avDBUG;	extern long long int	zd;
extern AV	*	avRdx;
extern AV	*	avICE;		extern SSize_t 	iC, iCª, iCO, zC, zzC, rel_iC;  	//	iC is the index of the current cube.  zC is the array index of the ending cube.
extern AV	*	avICE_;		extern long long int	zCs;
extern AV	*	avArg;		extern long long int	a, za; 					//	a list of integer value[s] to operate on.
extern SV	*	rvOut,				/*	arrayref to AV* avOut									*/
			*	rvArg,				/*	arrayref to AV* avArg									*/
			*	rvICE,				/*	arrayref to AV* avICE									*/
			*	rvICE_,				/*	arrayref to AV* avICE_									*/
			**	src,
			**	dst,
			**	Aº;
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

extern long long int	displacement;
extern ui08	/*	*pk,		*pq,		*/
			/*	*pkz, 	*pqz,	*/
			/*	*pk_,	*p_,	*/
			/*	*pkx, 	*pqx,	*/	
				q, q0, q1,		/*	q-field lengths, used generically	*/
				buf[];
extern const ui08	nube[16];		/*	null cube / new cube			*/
extern char		aString[],	ic, zc,
				exit_code;
extern void		_icepack_init(),
				_toText(),
				_toTextX(),
				_toHash0x7(),
				_toHash0x7F(),	_keys0x7F(),

				_commit_ea(),		_commit_ea¹(),
				_set(),			_set_norebal(),	_set_ea(),	_set_all(),	_set_all1(),
				_unset(),			_unset_norebal(),
			//	_alloc0x7(),
			//	_alloc0x7(),
				_peq0x7F_all(),
				_peq0x7_all(),
				_meq0x7F_all(),
			//	_dpeq0x7(),
				
				_ort_set();
			//	_tally0x7_unset(),
extern ui64		_peq0x7F_1x(),			_peq_ea(),	/* _peq_ea_norebal(), */
				_peq0x7_1x(),
				_meq0x7F_1x(),			_meq_ea();

extern	SV	*	toHex(		SV* rvICE);
extern bool		_addsUp(),
				_has(),
				_includes(),
				_excludes(),
				_contains(),
				_encompasses(),
				_checksOut(),
				_strikes();
extern ui64		x, y, z,				/*	common method arguments													*/
				Ac, Bc, Ec, E_,
				skip, hit, miss;			/*	the number of misses or collissions counted as a method processes arguments  		*/
extern ui64		iSV_peak, iSV_peak¹;