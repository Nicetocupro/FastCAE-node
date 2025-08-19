#ifndef WELD_POINT_INTERFACE_H
#define WELD_POINT_INTERFACE_H

//! 抽象类命名规则：
//! 1."I_xxx" 纯接口类（仅包含纯虚函数，无成员变量和实现）
//! 2."Abstract_xxx" 包含部分实现的抽象基类（如提供公共虚函数默认实现或成员变量）
//! 3."xxx_Base" 作为多个派生类的公共基类，可能包含非纯虚函数或工具方法
//! 4."xxx_Interface" 需要强调接口契约的场合，尤其是多态设计的核心模块
//! 
//! 接口契约：定义模块间交互规则的核心机制，它通过明确接口的语法规范和行为约束，确保不同组件在协作时遵循一致的预期。

//! 接口设计约定：
//! 1）尽可能简单，职责单一
//! 2）尽可能不引用标准库头文件
//! 3）不同模块之间的接口尽可能不要相互引用


#include <string>

/// <summary>
/// 焊点属性接口类
/// </summary>

class IWeldPoint
{
public:
    virtual ~IWeldPoint() = default;

	// GET INTERFACE
    virtual int IGetId() = 0;
	virtual double IGetY() = 0;
	virtual double IGetZ() = 0;
	virtual std::string IGetThickness() = 0;
	virtual std::string IGetWeldType() = 0;
	virtual std::string IGetFCMOrNFCM() = 0;

	// SET INTERFACE

	virtual void ISetY(double Y) = 0;
	virtual void ISetZ(double Z) = 0;
	virtual void ISetThickness(std::string thickness) = 0;
	virtual void ISetWeldType(std::string detailClass) = 0;
	virtual void ISetUtilization(std::string detailClass) = 0;
	virtual void ISetFCMOrNFCM(std::string FCMOrNFCM) = 0;
};

#endif