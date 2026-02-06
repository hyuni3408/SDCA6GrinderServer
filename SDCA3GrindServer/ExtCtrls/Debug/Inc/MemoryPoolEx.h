#if !defined(MEMORY_POOL_EX_H)
#define MEMORY_POOL_EX_H

#if _MSC_VER > 1000
#pragma once
#endif 

#include "ExtCtrlsDef.h"
#include <vector>
#include <afxmt.h>

#define mpalloc(_size)	((void*) CMemoryPoolEx::Allocate((size_t) _size))
#define	mpfree(p)		(CMemoryPoolEx::Dellocate((void*)p))

class EXT_API CMemoryPoolEx
{
public:
	CMemoryPoolEx();
	~CMemoryPoolEx();

public:
	static bool Initialize(size_t _BigBlockSize, size_t _BigBlockCnt, size_t _MediumBlockSize, size_t _MediumBlockCnt, size_t _SmallBlockSize, size_t _SmallBlockCnt);
	static void* Allocate(size_t _size);
	static void Dellocate(void* pBlock);
	static bool IsInitialize();

private:
	struct BlockInfo
	{
		bool bUse;
		size_t _BlockSize;
		void* pBlockAddr;
	};

	struct PageInfo
	{
		void* pPageAddr;
		std::vector<BlockInfo> vtBlock;

		size_t GetPageSize(){
			size_t ret = 0;
			for (auto & block : vtBlock)
				ret += block._BlockSize;

			return ret;
		}
	};
	
	void* m_pMemoryPool;
	void* m_pMemoryPoolEnd;
	size_t m_MemoryPoolSize;

	PageInfo m_BigPageInfo;
	PageInfo m_MediumPageInfo;
	PageInfo m_SmallPageInfo;

	static CMemoryPoolEx* m_pInstance;
	CCriticalSection m_csLocate;
};

#endif