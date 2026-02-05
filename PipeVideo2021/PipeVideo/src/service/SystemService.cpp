#include "SystemService.h"
#include <windows.h>
#include "SrodPipeVideoDefine.pb.h"
#include "PBSerializer.h"

SystemService::SystemService()
{

}

void SystemService::GetSystemPower(void* p_outParam, int* p_outLen)
{
    if (p_outParam == nullptr)
        return;
    Srod::PipeVideo::PowerStatus param;
    SYSTEM_POWER_STATUS powerStatus;
    GetSystemPowerStatus(&powerStatus);
    param.set_charge(powerStatus.ACLineStatus);
    param.set_power_value(powerStatus.BatteryLifePercent);
    param.set_power_flag(powerStatus.BatteryFlag);
    PBSerializer<Srod::PipeVideo::PowerStatus>::SerializeToArray(param, p_outParam, p_outLen);
}
