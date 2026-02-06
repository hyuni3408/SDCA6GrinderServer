#pragma once

static std::string to_str(int t)
{
	std::stringstream ss;
	ss << t;
	std::string str = ss.str();
	return str;
}

static std::string to_str(float t)
{
	std::stringstream ss;
	ss << t;
	std::string str = ss.str();
	return str;
}

static std::string to_str(long t)
{
	std::stringstream ss;
	ss << t;
	std::string str = ss.str();
	return str;
}

static std::string to_str(double t)
{
	std::stringstream ss;
	ss << t;
	std::string str = ss.str();
	return str;
}

static int from_str_to_int(std::string t)
{
	const char* buffer = t.c_str();
	int i = atoi(buffer);
	return i;
}

static long from_str_to_long(std::string t)
{
	const char* buffer = t.c_str();
	long i = atol(buffer);
	return i;
}

static double from_str_to_double(std::string t)
{
	const char* buffer = t.c_str();
	double i = atof(buffer);
	return i;
}

static float from_str_to_float(std::string t)
{
	const char* buffer = t.c_str();
	float i = (float)atof(buffer);
	return i;
}

static std::vector<std::string> from_str_split(std::string input, char delimiter)
{
	std::vector<std::string> answer;
	std::stringstream ss(input);
	std::string temp;

	while (getline(ss, temp, delimiter)) {
		answer.push_back(temp);
	}

	return answer;
};

static std::string from_str_remove_blank(std::string str)
{
	int nBlank = std::count(str.begin(), str.end(), ' ');

	std::remove(str.begin(), str.end(), ' ');

	return str.substr(0, str.length() - nBlank);
}

//#include <sstream>
//#include <string>
//#include <vector>
//#include <algorithm>
//#include <windows.h>
//#include <atlstr.h>

static std::wstring to_wstr(int t) {
	std::wstringstream ss;
	ss << t;
	return ss.str();
}

static std::wstring to_wstr(float t) {
	std::wstringstream ss;
	ss << t;
	return ss.str();
}

static std::wstring to_wstr(long t) {
	std::wstringstream ss;
	ss << t;
	return ss.str();
}

static std::wstring to_wstr(double t) {
	std::wstringstream ss;
	ss << t;
	return ss.str();
}

static int from_wstr_to_int(const std::wstring& t) {
	return _wtoi(t.c_str());
}

static long from_wstr_to_long(const std::wstring& t) {
	return _wtol(t.c_str());
}

static double from_wstr_to_double(const std::wstring& t) {
	return _wtof(t.c_str());
}

static float from_wstr_to_float(const std::wstring& t) {
	return static_cast<float>(_wtof(t.c_str()));
}

static std::vector<std::wstring> from_wstr_split(const std::wstring& input, wchar_t delimiter) {
	std::vector<std::wstring> result;
	std::wstringstream ss(input);
	std::wstring temp;

	while (std::getline(ss, temp, delimiter)) {
		result.push_back(temp);
	}

	return result;
}

static std::wstring from_wstr_remove_blank(const std::wstring& wstr) {
	std::wstring result;
	std::remove_copy_if(wstr.begin(), wstr.end(), std::back_inserter(result), iswspace);
	return result;
}

static std::wstring from_str_to_wstr(const std::string& str) {
	int nLen = MultiByteToWideChar(CP_UTF8, 0, str.c_str(), -1, nullptr, 0);
	if (nLen == 0) return L"";

	std::wstring wstr(nLen, L'\0');
	MultiByteToWideChar(CP_UTF8, 0, str.c_str(), -1, &wstr[0], nLen);

	return wstr;
}

static std::string from_wstr_to_str(const std::wstring& wstr) {
	int nLen = WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), -1, nullptr, 0, nullptr, nullptr);
	if (nLen == 0) return "";

	std::string str(nLen, '\0');
	WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), -1, &str[0], nLen, nullptr, nullptr);

	return str;
}

static CString from_str_to_CString(const std::string& str)
{
	return CString(from_str_to_wstr(str).c_str());
}

static CString from_wstr_to_CString(const std::wstring& wstr) {
	return CString(wstr.c_str());
}