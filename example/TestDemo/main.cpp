#include <iostream>
#include "WeldStressModule.h"
#include "WeldStress/IStressDataManager.h"

int main()
{
	// 应力文件路径

	std::string root = "D:\\windeployqt\\Input\\WeldStress\\Stress\\";
	std::vector<std::string> paths;
	paths.push_back(root + "OF1_BEAM_EndI_1.lis");
	paths.push_back(root + "OF1_BEAM_EndI_2.lis");
	paths.push_back(root + "OF1_BEAM_EndI_2.lis");
	paths.push_back(root + "OF1_BEAM_EndI_3.lis");
	paths.push_back(root + "OF1_BEAM_EndJ_1.lis");
	paths.push_back(root + "OF1_BEAM_EndJ_2.lis");
	paths.push_back(root + "OF1_BEAM_EndJ_3.lis");
	paths.push_back(root + "OF1_LINK_1.lis");
	paths.push_back(root + "OF1_LINK_2.lis");
	paths.push_back(root + "OF1_LINK_3.lis");
	paths.push_back(root + "OF1_PIPE_EndI_1.lis");
	paths.push_back(root + "OF1_PIPE_EndI_2.lis");
	paths.push_back(root + "OF1_PIPE_EndI_3.lis");
	paths.push_back(root + "OF1_PIPE_EndJ_1.lis");
	paths.push_back(root + "OF1_PIPE_EndJ_2.lis");
	paths.push_back(root + "OF1_PIPE_EndJ_3.lis");

	// 获取管理对象

	IStressDataManager* manager = StressModule::getInstance();

	// 读取应力文件，并解析

	manager->IImport(paths);

	return 0;
}