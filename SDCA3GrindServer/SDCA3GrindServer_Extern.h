#pragma once
#include "App_DefectManager.h"


extern bool SaveReport(IN const EChannel_SOCKET& eType, IN const CString& strGlass, IN const CString& strLot, IN const CString& strComment, IN GLASS_DATA& nData);

extern bool SaveLine_ReportString(OUT CString& strLine, IN const CString& strDate, IN const CString& strTime, IN const CString& strClientType, IN const CString& strGlass, IN const CString& strLot, IN GLASS_DATA& nData);
extern bool LoadMap_ReportString(OUT map<CString, stUnitReport>& mapDefectReview, IN const CString & stRootPath, IN CMVTime& tmStartTime, IN CMVTime& tmEndTime, IN const int& nSearchMode, IN const bool* bSelDefectType, IN const CString& stGlsID, IN const CString& stLotID);
extern bool Read_DefectReviewFile(OUT map<CString, stUnitReport>& mapDayDefectReview, IN CMVTime& tmStartTime, IN CMVTime& tmEndTime, IN const CString& stPathName, IN const int& nSearchMode, IN const bool* bSelDefectType, IN const CString& stGlsID, IN const CString& stLotID);
extern bool CheckGlassLotID(IN stUnitReport& unitReport, IN CString stGlsID, IN CString stLotID);
