// The following ifdef block is the standard way of creating macros which make exporting 
// from a DLL simpler. All files within this DLL are compiled with the LICCHECK_EXPORTS
// symbol defined on the command line. This symbol should not be defined on any project
// that uses this DLL. This way any other project whose source files include this file see 
// LICCHECK_API functions as being imported from a DLL, whereas this DLL sees symbols
// defined with this macro as being exported.
#ifdef LICCHECK_EXPORTS
#define LICCHECK_API __declspec(dllexport)
#else
#define LICCHECK_API __declspec(dllimport)
#endif

#ifdef __cplusplus
extern "C" {
#endif
/** @brief 라이선스 파일  검증
		@return 정상일 경우 0, 비정상일 경우 -1
		@param path 파일명, 절대경로 입력, 또는 그냥 파일명
		@code
			if( VerifyLicFile("lic.dat") == 0)
			{
				...
			}
			else
			{
				...
			}
		@endcode						
*/
LICCHECK_API int VerifyLicFile(char* path);
#ifdef  __cplusplus
}
#endif
