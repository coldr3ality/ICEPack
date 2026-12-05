#include	"_ICE.h"
#include "_AvMOD.h"

#define SvTYPE_STRING(		$SvT )			$SvT< svtype_cnt? svtype_names[	$SvT ]: "UNKNOWN"
#define SvTYPE_STRING_REF(	$SvT )			$SvT< svtype_cnt? svtype_names_ref[	$SvT ]: "UNKNOWN"
struct	EaCx { ui64 ª, º, ⁿ;	char loc;	};
extern ui64		ops;
extern HV	*	hvICE,
			*	hvArg,
			*	hvOut;
extern AV	*	avOut,
			*	avDBUG;	extern long long int	zd;
extern AV	*	avRdx;
extern AV	*	avICE;		extern long long int	iC, iCI, iCO, post_C, zC, zzC, rel_iC, less_iC;  	//	iC is the index of the current cube.  zC is the array index of the ending cube.
extern AV	*	avICE_;		extern long long int	zCs;
extern AV	*	avArg;		extern long long int	a, za; 					//	a list of integer value[s] to operate on.
extern SV	*	rvOut,				/*	arrayref to AV* avOut									*/
			*	rvArg,				/*	arrayref to AV* avArg									*/
			*	rvICE,				/*	arrayref to AV* avICE									*/
			*	rvICE_,				/*	arrayref to AV* avICE_									*/
			**	src,
			**	dst,
			**	Aº;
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

				_ctx_commit(),
				_set(),			_set_norebal(),	_set_ea(),	_set_all(),
				_unset(),			_unset_norebal(),
				_scroll_l(),
			//	_alloc0x7(),
			//	_alloc0x7(),
				_xalloc0x7F_all(),
				_xalloc0x7_all(),
			//	_dxalloc0x7(),
				
				_radix0x7_set();
			//	_radix0x7_unset(),
extern ui64		_xalloc0x7F_1x(),			_xalloc_ea(),	/* _xalloc_ea_norebal(), */
				_xalloc0x7_1x();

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
