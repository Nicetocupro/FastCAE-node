#pragma once

#include "WeldStress/IStressDataManager.h"
#include <string>

#ifdef STRESS_DATA_MANAGER_EXPORT
#define STRESS_M_API __declspec(dllexport)
#else
#define STRESS_M_API __declspec(dllimport)
#endif

namespace StressModule{

/**********************************************************************
* 获取应力数据管理对象
* @return 应力数据管理对象
**********************************************************************/
STRESS_M_API IStressDataManager* getInstance();

/**********************************************************************
* 获取应力数据管理对象，同时导入解析应力数据
* @param filesDir 应力文件所在文件路径
* @return 应力数据管理对象
**********************************************************************/
STRESS_M_API IStressDataManager* getInstance(std::string filesDir);

}