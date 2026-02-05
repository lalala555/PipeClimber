#include "PropertyFactory.h"
//#include "VideoProperty.h"

PropertyFactory* PropertyFactory::m_Instance = nullptr;
VideoProperty* PropertyFactory::m_Obj = nullptr;

PropertyFactory::PropertyFactory()
{

}

PropertyFactory* PropertyFactory::Instance()
{
    if (m_Instance == nullptr)
        m_Instance = new PropertyFactory();
    return m_Instance;
}

VideoProperty* PropertyFactory::GetObj()
{
    return m_Obj;
}

//void PropertyFactory::ClearInstance()
//{
//    if (m_Obj != nullptr)
//    {
//        delete m_Obj;
//        m_Obj = nullptr;
//    }
//    if (m_Instance != nullptr)
//    {
//        delete m_Instance;
//        m_Instance = nullptr;
//    }
//}

