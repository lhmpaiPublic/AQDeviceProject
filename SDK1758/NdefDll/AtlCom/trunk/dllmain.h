// dllmain.h : 모듈 클래스의 선언입니다.

class CAQModuleServerModule : public CAtlDllModuleT< CAQModuleServerModule >
{
public :
	DECLARE_LIBID(LIBID_AQModuleServerLib)
	DECLARE_REGISTRY_APPID_RESOURCEID(IDR_AQMODULESERVER, "{CE931FC6-B310-4F89-9B11-617108E0E502}")
};

extern class CAQModuleServerModule _AtlModule;
