#pragma warning(disable: 4464)
#include "../test.h"
#include <bhavesh_silence.h>

bool test_0() {
	static_assert( bhavesh::is_silenced<bhavesh::silence<bhavesh::silence_both>, bhavesh::silence<bhavesh::silence_both>>::value, "");
	static_assert( bhavesh::is_silenced<bhavesh::silence<bhavesh::silence_both>, bhavesh::silence<bhavesh::silence_more>>::value, "");
	static_assert( bhavesh::is_silenced<bhavesh::silence<bhavesh::silence_both>, bhavesh::silence<bhavesh::silence_less>>::value, "");
	static_assert( bhavesh::is_silenced<bhavesh::silence<bhavesh::silence_both>, bhavesh::silence<bhavesh::silence_none>>::value, "");
	
	static_assert(!bhavesh::is_silenced<bhavesh::silence<bhavesh::silence_more>, bhavesh::silence<bhavesh::silence_both>>::value, "");
	static_assert( bhavesh::is_silenced<bhavesh::silence<bhavesh::silence_more>, bhavesh::silence<bhavesh::silence_more>>::value, "");
	static_assert(!bhavesh::is_silenced<bhavesh::silence<bhavesh::silence_more>, bhavesh::silence<bhavesh::silence_less>>::value, "");
	static_assert( bhavesh::is_silenced<bhavesh::silence<bhavesh::silence_more>, bhavesh::silence<bhavesh::silence_none>>::value, "");
	
	static_assert(!bhavesh::is_silenced<bhavesh::silence<bhavesh::silence_less>, bhavesh::silence<bhavesh::silence_both>>::value, "");
	static_assert(!bhavesh::is_silenced<bhavesh::silence<bhavesh::silence_less>, bhavesh::silence<bhavesh::silence_more>>::value, "");
	static_assert( bhavesh::is_silenced<bhavesh::silence<bhavesh::silence_less>, bhavesh::silence<bhavesh::silence_less>>::value, "");
	static_assert( bhavesh::is_silenced<bhavesh::silence<bhavesh::silence_less>, bhavesh::silence<bhavesh::silence_none>>::value, "");
	
	static_assert(!bhavesh::is_silenced<bhavesh::silence<bhavesh::silence_none>, bhavesh::silence<bhavesh::silence_both>>::value, "");
	static_assert(!bhavesh::is_silenced<bhavesh::silence<bhavesh::silence_none>, bhavesh::silence<bhavesh::silence_more>>::value, "");
	static_assert(!bhavesh::is_silenced<bhavesh::silence<bhavesh::silence_none>, bhavesh::silence<bhavesh::silence_less>>::value, "");
	static_assert( bhavesh::is_silenced<bhavesh::silence<bhavesh::silence_none>, bhavesh::silence<bhavesh::silence_none>>::value, "");

	return true;
}