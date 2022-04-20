#pragma once
#include <iostream>

#define dbglog(MSG) std::cout << MSG << std::endl;
#define dbgval(VAL) std::cout << #VAL << ": " << VAL << std::endl;

#ifdef _DEBUG
	#define do_once(EXPR) {															\
		static bool DoOnce;															\
		if (DoOnce == false){														\
			DoOnce = true;															\
			EXPR;																	\
		}																			\
	}

	#define myassert(EXPR) if ((EXPR)){dbglog(#EXPR" was false"); __debugbreak(); }

#else

	#define do_once(expr);
	#define myassert(expr);

#endif

#define global_variable static
