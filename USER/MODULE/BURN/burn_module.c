#include "Extern_Flash_Burn.h"
#include "burn_module.h"
#include "sys_data.h"
#include "debug.h"
#include "stdbool.h"

bool burn_fir_end = 0;
bool burn_license_end = 1;
bool burn_rollcode_end = 1;
bool burn_p2pid_end = 1;

void vBurnModuleBurnHandle(void)
{
    uint8_t need_burn_sign = 0, i = 0;

		//TRACE_WP("Flash prvBurnModuleBurnHandle \r\n");
    for(i = 0 ; i < NEED_BURN_SIGN_END ; i++)
    {
        if(burn_tool_self_save_info.burn_info_sign & ((uint16_t)1 << i))
        {
            need_burn_sign = i + 1;
            switch (need_burn_sign)
            {
                case NEED_BURN_FIR_SIGN: 
                {
										if(burn_fir_end == 0)
										{
												switch(burn_tool_self_save_info.burn_support_chip)
												{
														case NOW_BURN_CHIP_BL602:  
														{ 
															xBurnBl602FirHandle(); 
														} break;
														case NOW_BURN_CHIP_FLASH:  
														{ 
															xBurnFlashFirHandle();
														} break;
														case NOW_BURN_CHIP_AB2036A:  
														{ 
															xBurnAB2036AFirHandle();
														} break;
														case NOW_BURN_CHIP_CP601A|NOW_BURN_CHIP_CP6018:  
														{ 
															;
														} break;
												}
										}
                }break;              

                case NEED_BURN_LICENSE_SIGN:  
                {
                    if(burn_license_end == 0)
										{											
												switch(burn_tool_self_save_info.burn_support_chip)
												{
														case NOW_BURN_CHIP_BL602:  
														{ 
															xBurnLicenseHandle(); 
														} break;
														case NOW_BURN_CHIP_FLASH:  
														{ 
															at_cmd_extern_into_count_handle();
														} break;
														case NOW_BURN_CHIP_AB2036A:  
														{ 
															at_extern_get_AB2036A_fw_ver_handle();
														} break;
														case NOW_BURN_CHIP_CP601A|NOW_BURN_CHIP_CP6018:  
														{ 
															;
														} break;
												}	
										}											
                }break;	

                case NEED_BURN_P2P_SIGN:   
								{
									  if(burn_p2pid_end == 0)
										{		
												switch(burn_tool_self_save_info.burn_support_chip)
												{
														
												}
										}
								}
                break;	
								
                case NEED_BURN_ROLLING_CODE_SIGN:  
								{
										if(burn_rollcode_end == 0)
										{		
												switch(burn_tool_self_save_info.burn_support_chip)
												{
														case NOW_BURN_CHIP_CP601A|NOW_BURN_CHIP_CP6018:  
														{ 
															;
														} break;
												}
										}
								}
                break;		
								
                default:break;
            }
        }
    }


}