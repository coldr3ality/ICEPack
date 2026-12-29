enum	ctx{ exo, init, inter, epi, intra };
struct	EaCx { ui64 ª, º, ⁿ;	enum ctx loc;	};
struct	EaCx¹ {	short const tº, uº, vº, wº; //contextual buffer partition start/end
	enum	ctx loc;
	bool 	bal_iC;
	
	AV	*	avICE;
	SV	**	Aº;
	
	//		ixº,   	ixª,	izª,		inª,	ixhp,	izΩ;
	short	ixº,		ixª,	izª,   	inª,	ixH,		izΩ,		u, v, w,		/* 	cursor	*/
		/*	^		^	^		^	^		^end of fragment omega				*/
		/*	|		|	|		|	*end of null range / start of highpass				*/
		/*	|		|	|		*start of null range									*/
		/*	|		|	*end of active range										*/
		/*	|		*start of active range											*/
		/*	*start of fragment 0													*/
	/*		koª	*/
			oc;	/*	ki,		kz,							*/
	char	/*	^	*/	ic,		zc,		
	/*		|		^	*/	zcΩ;
	/*		|		|		^							*/
	/*		|		|		*keybyte caboose				*/
	/*		|		*keybyte iterator						*/
	/*		*keybyte offset								*/
	unsigned char	*cube,		*pq,		//<-- active cube
				*cubeΩ;				//<-- cube "omega" (the previously active cube)
	/*			^SvPVbyte() pointers	*/
	const unsigned char  id;	//<--context id is the bla

/*	laminar octal succinct rank select structure	LOSRSS
	succinct radix octree
	radical octree bitvector					ROctree
	succinct radical bitvector 				SRBV
	RadVec
	*/

	SSize_t	oC,	iC,		iCª,		iCΩ,		zC, zzC, nC, iSV, dsc, rel_iC, step_iC;
	SV			*sv,		*svª,	*svΩ;
	STRLEN		CS,		CSª,		CSΩ;

	};		

//struct	EaCx² {
//	SV		*	rSeq_SV[	10240 ];	//	temporary holding of SV* fragments pending av_commit()
//	SSize_t 		rSeqiSV[	5632 ],	//	source rSeq_SV index 			
//				rSeqIns[	5632 ],	//	number of SVs to insert			
//				rSeqCut[	5632 ],	//	number of leading SVs to remove
//				rSeqSrc[	5632 ],	//	source index						
//				rSeqDst[	5632 ],	//	destination index
//				unsigned char	RW[	5632 ];		/* read/write status enumerator			*/
//		unsigned	long long int	A[	5632 ],		/* relative coord.s	which define	each negative cyclum phase	in	matrix { A[], B[], E[], L[] }	*/
//							B[	5632 ],		/* relative coord.s	which define	each positive cyclum phase	in	matrix { A[], B[], E[], L[] }	*/
//							E[	5632 ];		/* "Edge" values	which bound	the absolute coordinates	in	matrix { A[], B[], E[], L[] }	*/
//					ui08 	I[	5632 ],		/* cycla indeces	which align	pre/post op keybytes		in	char *	cube			*/
//							K[	5632 ],		/* header codes	which encode	variable q-data layout		in	char *	cube			*/
//							L[	5632 ]; 		/* q-data lengths	which define	each read increment		in	char *	cube			*/
//					ui16		O[	5632 ],		/* q-data offsets	which mark	each read position			in	char *	cube			*/
//							Oª[	5632 ];		/* q-data offsets	which mark	each write position			in	char *	cube			*/
//			};

