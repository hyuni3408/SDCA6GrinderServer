#if !defined(EXT_CTRLS_DEF_H)
#define EXT_CTRLS_DEF_H

#if defined(DLL_EXPORT)
#define EXT_API		__declspec(dllexport)
#else
#define EXT_API		__declspec(dllimport)
#endif


typedef struct tagContainControl
{
	virtual void AddContainControl(tagContainControl* pCtrl) = 0;
	virtual void SetContainer(tagContainControl* pContainer) = 0;
	virtual void UpdatedContainer() = 0;
}ContainControl, *LPContainControl;


#endif