#ifndef _PROPERTY_FACTORY_H_
#define _PROPERTY_FACTORY_H_

class VideoProperty;
class PropertyFactory
{
private:
    PropertyFactory();

public:
    static PropertyFactory* Instance();
    static VideoProperty* CreateObj();
    static VideoProperty* GetObj();
    static void ClearInstance();


private:
    static PropertyFactory* m_Instance;
    static VideoProperty* m_Obj;
};

#endif