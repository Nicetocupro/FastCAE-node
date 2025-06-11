/**
 * @file mainWindow.cpp
 * @brief 主窗口类源文件
 * @author FastCAE研发小组(fastcae@diso.cn)
 * @version 2.5.0
 * @date 2022-03-29 16:12
 * @copyright Copyright (c) Since 2020 青岛数智船海科技有限公司  All rights reserved.
 *
 * ============================================================================
 * Program:   FastCAE
 *
 * Copyright (c) Since 2020 青岛数智船海科技有限公司  All rights reserved.
 * See License or http://www.fastcae.com/ for details.
 *
 * BSD 3-Clause License
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED.
 * ==================================================================================
 */
#include "MainWindow.h"

#include "ConfigOptions/ConfigOptions.h"
#include "ConfigOptions/GeometryConfig.h"
#include "ConfigOptions/GlobalConfig.h"
#include "ConfigOptions/MeshConfig.h"
#include "ConfigOptions/PostConfig.h"
#include "ConfigOptions/ProjectTreeConfig.h"
#include "CustomizerHelper.h"
#include "DialogAbout.h"
#include "Geometry/geometryData.h"
#include "GeometryWidgets/dialogSketchPlane.h"
#include "GmshModule/GmshModule.h"
#include "IO/IOConfig.h"
#include "MainWidgets/ControlPanel.h"
#include "MainWidgets/DialogCreateGeoComponent.h"
#include "MainWidgets/DialogCreateSet.h"
#include "MainWidgets/DialogFilterMesh.h"
#include "MainWidgets/DialogVTKTransform.h"
#include "MainWidgets/messageWindow.h"
#include "MainWidgets/preWindow.h"
#include "MainWidgets/ProcessWindow.h"
#include "MainWidgets/projectSolveDialog.h"
#include "MainWindowPy.h"
#include "MeshData/meshKernal.h"
#include "MeshData/meshSingleton.h"
#include "ModelData/modelDataBaseExtend.h"
#include "ModelData/modelDataSingleton.h"
#include "ModuleBase/ModuleBase.h"
#include "ModuleBase/ModuleType.h"
#include "ModuleBase/ThreadTaskManager.h"
#include "PluginManager/PluginManager.h"
#include "PythonModule/PyAgent.h"
#include "SARibbonMWUi.h"
#include "Settings/BusAPI.h"
#include "Settings/GraphOption.h"
#include "SignalHandler.h"
#include "SolverControl/DialogSolverManager.h"
#include "SubWindowManager.h"
#include "Translator.h"

#include <QApplication>
#include <QCloseEvent>
#include <QDebug>
#include <QDesktopServices>
#include <QFileDialog>
#include <QLabel>
#include <QList>
#include <QMdiSubWindow>
#include <QMessageBox>
#include <QSignalMapper>
#include <QTreeWidgetItem>
#include <QGroupBox>

// ribbon
#include "SARibbonBar/SARibbonBar.h"
#include "SARibbonBar/SARibbonCategory.h"
#include "SARibbonBar/SARibbonContextCategory.h"
#include "SARibbonBar/SARibbonPannel.h"
#include "SARibbonBar/SARibbonTabBar.h"
// Post
#include "Common/Types.h"
#include "PostInterface/AnimationToolBar.h"
#include "PostInterface/RenderDirector.h"

#include <qsplitter.h>
#include <qlayout.h>
#include <qinputdialog.h>
#include <qtabwidget.h>
#include <QTimer>

#include "view/widget/allnodelist.h"
#include "view/widget/nodeinfo.h"
#include "view/widget/nodecanvas.h"
#include "../../node-editor/view/widget/NodePropertyEditor/NodePropertyEditor.h"
#include "view/widget/canvasmodel.h"
#include "view/widget/fileView.h"

#include "view/widget/nodeList/nodeListWidget.h"
#include "model/nodeList/nodeModel.h"

namespace GUI {
	MainWindow::MainWindow(bool useRibbon)
		: SARibbonMainWindow(nullptr, useRibbon)
		, _ui(new Ui::MainWindowRibbon)
		, m_nodeModel(std::make_unique<NodeModel>())
	{
		if(useRibbon) {
			_ui->setupRibbonUi(this);
			// ribbon customize
			// MainWindow的初始化，生成QAction
			// 生成ribbon布局
			m_ribbonActionMgr = new SARibbonActionsManager(static_cast<SARibbonMainWindow*>(this));
			m_ribbonActionMgr->setAllActionCanCustomize(true); // 设置所有管理的action可编辑
		} else {
			_ui->setupUi(this);
		}

		this->setContextMenuPolicy(Qt::NoContextMenu);
		QString lang = Setting::BusAPI::instance()->getLanguage();

		registerMoudel();
		_signalHandler	  = new SignalHandler(this);
		_translator		  = new Translator();
		_subWindowManager = new SubWindowManager(this, _ui->mdiArea, _signalHandler, _controlPanel);
		setPostAnimationToolBar(useRibbon);
		connectSignals();
		//		registerMoudel();

		_ui->mdiArea->setViewMode(QMdiArea::TabbedView);
		_ui->mdiArea->setTabPosition(QTabWidget::North);
		_ui->mdiArea->setTabShape(QTabWidget::Rounded);

		this->ChangeLanguage(lang);
		QString workingdir = Setting::BusAPI::instance()->getWorkingDir();
		if(workingdir.isEmpty())
			setWorkingDir();

		Setting::BusAPI::instance()->setMainWindow(this);
		Setting::GraphOption* gp = Setting::BusAPI::instance()->getGraphOption();
		_ui->actionDisplayPoint->setChecked(gp->isShowGeoPoint());
		_ui->actionDisplayCurve->setChecked(gp->isShowGeoEdge());
		_ui->actionDisplayFace->setChecked(gp->isShowGeoSurface());
		this->setGeometryDisplay();
		updateRecentMenu();
		setCurrentFile("");

		this->startSketch(false);

		QString slogo = ConfigOption::ConfigOption::getInstance()->getGlobalConfig()->getLogo();
		this->setIcon(QApplication::applicationDirPath() + "/../ConfigFiles/icon/" + slogo);

		_signalHandler->updateActionsStates();
		MainWindowPy::init(this, _signalHandler);

		Gmsh::GmshModule::getInstance(this);

		this->showGraphRange(0, 0);

		Py::PythonAgent::getInstance()->initialize(this);
		Plugins::PluginManager::getInstance()->loadPlugs(this);

		_customizerHelper = new CustomizerHelper(this, _ui);
		_customizerHelper->registerInterface();

		_subWindowManager->openPreWindow();
		isLoadRecordScripFile();

		// ribbon customize
		// MainWindow的构造函数最后
		if(useRibbon) {
			const QString strCostomizePath =
				QApplication::applicationDirPath() + "/customization.xml";
			sa_apply_customize_from_xml_file(strCostomizePath, this, m_ribbonActionMgr);
		}

		// 替换画布
		replaceWithMyCanvas();
	}

	MainWindow::~MainWindow()
	{
		Py::PythonAgent::getInstance()->finalize();
		Plugins::PluginManager::getInstance()->releasePlugs();
		Gmsh::GmshModule::getInstance(this)->finalize();

		ModuleBase::ThreadTaskManager::getInstance()->clearThreadTaskList();

		if(_signalHandler != nullptr)
			delete _signalHandler;
		if(_controlPanel != nullptr)
			delete _controlPanel;
		if(_messageWindow != nullptr)
			delete _messageWindow;
		if(_processWindow != nullptr)
			delete _processWindow;
		if(_ui != nullptr)
			delete _ui;
		_ui = nullptr;

		if(_translator != nullptr)
			delete _translator;
		if(_viewSignalMapper != nullptr)
			delete _viewSignalMapper;
		if(_selectSignalMapper != nullptr)
			delete _selectSignalMapper;
		//		if (_displayModeSignalMapper != nullptr)   delete _displayModeSignalMapper;
		if(_recentFileMapper != nullptr)
			delete _recentFileMapper;
		if(_recentMenu != nullptr)
			delete _recentMenu;
		if(_graphRange != nullptr)
			delete _graphRange;
		if(_customizerHelper != nullptr)
			delete _customizerHelper;
		if(_postToolBar != nullptr)
			delete _postToolBar;

		// ribbon customize
		if(m_ribbonActionMgr != nullptr) {
			delete m_ribbonActionMgr;
		}
	}

	void MainWindow::connectSignals()
	{
		connect(this, SIGNAL(closeMainWindow()), this, SLOT(closeWindow()));
		connect(this, SIGNAL(sendInfoToStatesBar(QString)), this, SLOT(setStatusBarInfo(QString)));
		//		connect(this, SIGNAL(importMeshByNamesSig(QString)), this,
		// SLOT(importMesh(QString)));
		connect(this, SIGNAL(importMeshDataSetSig(vtkDataSet*)), this,
				SLOT(importMeshDataset(vtkDataSet*)));
		connect(this, SIGNAL(printMessageSig(Common::Message, QString)), this,
				SLOT(printMessage(Common::Message, QString)));

		connect(_ui->actionNew, SIGNAL(triggered()), this, SLOT(on_actionNew()));
		connect(_ui->actionOpen, SIGNAL(triggered()), this, SLOT(on_actionOpen()));
		connect(_ui->actionSave, SIGNAL(triggered()), this, SLOT(on_actionSave()));
		connect(_ui->actionSaveAs, SIGNAL(triggered()), this, SLOT(on_actionSaveAs()));
		connect(_ui->actionWorkingDir, SIGNAL(triggered()), this, SLOT(setWorkingDir()));
		connect(_ui->actionImportMesh, SIGNAL(triggered()), this, SLOT(on_importMesh()));
		connect(_ui->actionExportMesh, SIGNAL(triggered()), this, SLOT(on_exportMesh()));
		connect(_ui->actionImportGeometry, SIGNAL(triggered()), this, SLOT(on_importGeometry()));
		connect(_ui->actionExportGeometry, SIGNAL(triggered()), this, SLOT(on_exportGeometry()));
		connect(_ui->actionClose, SIGNAL(triggered()), this, SLOT(closeWindow()));
		connect(_ui->actionSolver_Manager, SIGNAL(triggered()), this, SLOT(on_solverManager()));
		connect(_ui->actionSolve, SIGNAL(triggered()), this, SLOT(on_solve()));
		connect(_ui->actionSolve_Options, SIGNAL(triggered()), this, SLOT(on_solveOption()));
		connect(_ui->actionGraph_Options, SIGNAL(triggered()), this, SLOT(on_graphOption()));
		connect(_ui->actionAbout, SIGNAL(triggered()), this, SLOT(on_about()));
		connect(_ui->actionUser_Manual, SIGNAL(triggered()), this, SLOT(on_userManual()));
		connect(_ui->actionCreate_Set, SIGNAL(triggered()), this, SLOT(on_CreateSet()));
		connect(_ui->actionCreateGeoComponent, SIGNAL(triggered()), this,
				SLOT(on_CreateGeoComponent()));
		connect(_ui->actionSave_Script, SIGNAL(triggered()), this, SLOT(on_SaveScript()));
		connect(_ui->actionExecute_Script, SIGNAL(triggered()), this, SLOT(on_ExecuateScript()));
		connect(_ui->actionPluginManager, SIGNAL(triggered()),
				Plugins::PluginManager::getInstance(), SLOT(manage()));
		connect(_ui->actionFilterMesh, SIGNAL(triggered()), this, SLOT(on_FilterMesh()));
		connect(_ui->actionVTKTranslation, SIGNAL(triggered()), this, SLOT(on_VTKTranslation()));

		// 设置视角
		_viewSignalMapper = new QSignalMapper(this);
		connect(_ui->actionFitView, SIGNAL(triggered()), _viewSignalMapper, SLOT(map()));
		connect(_ui->actionViewXPlus, SIGNAL(triggered()), _viewSignalMapper, SLOT(map()));
		connect(_ui->actionViewXMinus, SIGNAL(triggered()), _viewSignalMapper, SLOT(map()));
		connect(_ui->actionViewYPlus, SIGNAL(triggered()), _viewSignalMapper, SLOT(map()));
		connect(_ui->actionViewYMinus, SIGNAL(triggered()), _viewSignalMapper, SLOT(map()));
		connect(_ui->actionViewZPlus, SIGNAL(triggered()), _viewSignalMapper, SLOT(map()));
		connect(_ui->actionViewZMinus, SIGNAL(triggered()), _viewSignalMapper, SLOT(map()));
		_viewSignalMapper->setMapping(_ui->actionFitView, QString("fit"));
		_viewSignalMapper->setMapping(_ui->actionViewXPlus, QString("XPlus"));
		_viewSignalMapper->setMapping(_ui->actionViewXMinus, QString("XMinus"));
		_viewSignalMapper->setMapping(_ui->actionViewYPlus, QString("YPlus"));
		_viewSignalMapper->setMapping(_ui->actionViewYMinus, QString("YMinus"));
		_viewSignalMapper->setMapping(_ui->actionViewZPlus, QString("ZPlus"));
		_viewSignalMapper->setMapping(_ui->actionViewZMinus, QString("ZMinus"));
		connect(_viewSignalMapper, SIGNAL(mapped(QString)), _subWindowManager,
				SLOT(setView(QString)));
		// 设置mesh选择模式
		_selectSignalMapper = new QSignalMapper(this);
		connect(_ui->actionSelectOff, SIGNAL(triggered()), _selectSignalMapper, SLOT(map()));
		// connect(_ui->actionSelectGeoBody, SIGNAL(triggered()), _selectSignalMapper, SLOT(map()));
		connect(_ui->actionSelectMeshNode, SIGNAL(triggered()), _selectSignalMapper, SLOT(map()));
		connect(_ui->actionSelectMeshCell, SIGNAL(triggered()), _selectSignalMapper, SLOT(map()));
		connect(_ui->actionBoxMeshNode, SIGNAL(triggered()), _selectSignalMapper, SLOT(map()));
		connect(_ui->actionBoxMeshCell, SIGNAL(triggered()), _selectSignalMapper, SLOT(map()));
		_selectSignalMapper->setMapping(_ui->actionSelectOff, (int)ModuleBase::SelectModel::None);
		//_selectSignalMapper->setMapping(_ui->actionSelectGeoBody,
		//(int)ModuleBase::SelectModel::GeometryBody);
		_selectSignalMapper->setMapping(_ui->actionSelectMeshNode,
										(int)ModuleBase::SelectModel::MeshNode);
		_selectSignalMapper->setMapping(_ui->actionSelectMeshCell,
										(int)ModuleBase::SelectModel::MeshCell);
		_selectSignalMapper->setMapping(_ui->actionBoxMeshNode,
										(int)ModuleBase::SelectModel::BoxMeshNode);
		_selectSignalMapper->setMapping(_ui->actionBoxMeshCell,
										(int)ModuleBase::SelectModel::BoxMeshCell);
		connect(_selectSignalMapper, SIGNAL(mapped(int)), this, SIGNAL(selectModelChangedSig(int)));
		connect(_selectSignalMapper, SIGNAL(mapped(int)), this, SLOT(selectModelChanged(int)));
		// 网格显示模式
		//		_displayModeSignalMapper = new QSignalMapper(this);
		connect(_ui->actionDisplayNode, SIGNAL(triggered()), this, SLOT(setMeshDisplay()));
		connect(_ui->actionPreDisplayWireFrame, SIGNAL(triggered()), this, SLOT(setMeshDisplay()));
		connect(_ui->actionDisplaySurface, SIGNAL(triggered()), this, SLOT(setMeshDisplay()));
		// 几何显示模式(点、线、面)
		connect(_ui->actionDisplayPoint, SIGNAL(triggered()), this, SLOT(setGeometryDisplay()));
		connect(_ui->actionDisplayCurve, SIGNAL(triggered()), this, SLOT(setGeometryDisplay()));
		connect(_ui->actionDisplayFace, SIGNAL(triggered()), this, SLOT(setGeometryDisplay()));
		// 设置几何选取模式(点、线、面)
		_selectGeometryModeMapper = new QSignalMapper(this);
		connect(_ui->actionSelectOff, SIGNAL(triggered()), _selectGeometryModeMapper, SLOT(map()));
		connect(_ui->actionSelectPoint, SIGNAL(triggered()), _selectGeometryModeMapper,
				SLOT(map()));
		connect(_ui->actionSelectCurve, SIGNAL(triggered()), _selectGeometryModeMapper,
				SLOT(map()));
		connect(_ui->actionSelectFace, SIGNAL(triggered()), _selectGeometryModeMapper, SLOT(map()));
		connect(_ui->actionSelectGeometryBody, SIGNAL(triggered()), _selectGeometryModeMapper,
				SLOT(map()));
		_selectGeometryModeMapper->setMapping(_ui->actionSelectOff,
											  (int)ModuleBase::SelectModel::None);
		_selectGeometryModeMapper->setMapping(_ui->actionSelectPoint,
											  (int)ModuleBase::SelectModel::GeometryWinPoint);
		_selectGeometryModeMapper->setMapping(_ui->actionSelectCurve,
											  (int)ModuleBase::SelectModel::GeometryWinCurve);
		_selectGeometryModeMapper->setMapping(_ui->actionSelectFace,
											  (int)ModuleBase::SelectModel::GeometryWinSurface);
		_selectGeometryModeMapper->setMapping(_ui->actionSelectGeometryBody,
											  (int)ModuleBase::SelectModel::GeometryWinBody);

		connect(_selectGeometryModeMapper, SIGNAL(mapped(int)), this,
				SLOT(selectGeometryModelChanged(int)));
		connect(_selectGeometryModeMapper, SIGNAL(mapped(int)), this,
				SIGNAL(selectModelChangedSig(int)));

		connect(_ui->actionPre_Window, SIGNAL(triggered()), _subWindowManager,
				SLOT(openPreWindow()));

		connect(this, SIGNAL(importGeometrySig(QStringList)), this,
				SLOT(importGeometry(QStringList)));
		connect(this, SIGNAL(exportGeometrySig(QString)), this, SLOT(exportGeometry(QString)));

		connect(_ui->actionCreate_Sketch, SIGNAL(triggered()), this, SLOT(on_sketchClicked()));
		connect(this, SIGNAL(showGraphRangeSig(double, double)), this,
				SLOT(showGraphRange(double, double)));
		connect(this, SIGNAL(startSketchSig(bool, double*, double*)), this,
				SLOT(startSketch(bool)));
		//		connect(this, SIGNAL(updateActionsStatesSig()), this, SLOT(updateActionsStates()));
		connect(this, SIGNAL(updatePreMeshActorSig()), this, SLOT(updatePreMeshActor()));
		connect(this, SIGNAL(updatePreGeometryActorSig()), this, SLOT(updatePreGeometryActor()));

		connect(this, SIGNAL(openPlot()), _signalHandler, SLOT(openPlotFile()));
	}

	void MainWindow::registerMoudel()
	{
		/// 添加ProjectWindow
		_controlPanel = new MainWidget::ControlPanel(this);
		_controlPanel->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea);
		addDockWidget(Qt::LeftDockWidgetArea, _controlPanel);
		this->setCorner(Qt::Corner::BottomLeftCorner, Qt::LeftDockWidgetArea);
		/// 添加MessageWindow
		_messageWindow = new MainWidget::MessageWindow(this);
		_messageWindow->setAllowedAreas(Qt::BottomDockWidgetArea | Qt::TopDockWidgetArea);
		addDockWidget(Qt::BottomDockWidgetArea, _messageWindow);
		/// 添加ProcessWindow
		_processWindow = new MainWidget::ProcessWindow(this);
		_processWindow->setAllowedAreas(Qt::BottomDockWidgetArea | Qt::TopDockWidgetArea);
		addDockWidget(Qt::BottomDockWidgetArea, _processWindow);
	}

	Ui::MainWindowRibbon* MainWindow::getUi()
	{
		return _ui;
	}

	Translator* MainWindow::GetTranslator()
	{
		return _translator;
	}

	void MainWindow::setStatusBarInfo(QString info)
	{
		_ui->statusbar->showMessage(info, 10000);
	}

	void MainWindow::setMD5(const QString& md5)
	{
		_MD5 = md5;
	}

	void MainWindow::setCurrentFile(const QString& file)
	{
		if(!file.isEmpty()) {
			QFileInfo F(file);
			if(!F.exists())
				return;
			_currentFile = F.absoluteFilePath();
		}

		QString						lang = Setting::BusAPI::instance()->getLanguage();
		QString						title;
		ConfigOption::GlobalConfig* g =
			ConfigOption::ConfigOption::getInstance()->getGlobalConfig();

		title = g->getSoftName();
		if(lang.toLower() == "chinese")
			title = g->getChineseName();
		if(title.isEmpty())
			title = "FastCAE";
		if(!_currentFile.isEmpty())
			title = QString("%1-[%2]").arg(title).arg(_currentFile);

		this->setWindowTitle(title);
	}

	void MainWindow::updatePreMeshActor()
	{
		_subWindowManager->updatePreMeshActor();
	}

	void MainWindow::updatePreGeometryActor()
	{
		_subWindowManager->updatePreGeometryActor();
	}

	void MainWindow::closeEvent(QCloseEvent* event)
	{
		QString md5 = _signalHandler->getMD5();
		if(md5 != _MD5) {
			int nRet =
				QMessageBox::warning(this, tr("Save"), tr("Do you want to save before exit ?"),
									 tr("Yes"), tr("No"), tr("Cancel"));

			switch(nRet) {
				case 2:
					event->ignore();
					return;
				case 0:
					this->on_actionSave();
				case 1:
					// clean data
				default:
					break;
			}
			if(nullptr != event)
				event->accept();
		}
		//		if (!_designModel)
		_subWindowManager->closeAllSubWindow();
		Setting::BusAPI::instance()->writeINI();
	}

	void MainWindow::closeWindow()
	{
		close();
	}

	void MainWindow::ChangeLanguage(QString lang)
	{
		Setting::BusAPI::instance()->setLanguage(lang);
		if(nullptr == _ui)
			return;
		if(lang == "English") {
			_ui->actionChinese->setChecked(false);
			_ui->actionEnglish->setChecked(true);
			_translator->toEnglish();
		} else if(lang == "Chinese") {
			_ui->actionChinese->setChecked(true);
			_ui->actionEnglish->setChecked(false);
			_translator->toChinese();
		}

		Plugins::PluginManager::getInstance()->reTranslate(lang);
		if(isUseRibbon())
			_ui->retranslateRibbonUi(this);
		else
			_ui->retranslateUi(this);

		if(_recentMenu != nullptr)
			_recentMenu->setTitle(tr("Recent"));

		_controlPanel->reTranslate();
		_messageWindow->reTranslate();
		_subWindowManager->reTranslate();
		if(_processWindow != nullptr)
			_processWindow->reTranslate();

		ConfigOption::GlobalConfig* g =
			ConfigOption::ConfigOption::getInstance()->getGlobalConfig();
		QString title = "FastCAE";
		if(lang.toLower() == "chinese") {
			QString f = g->getChineseName();
			if(!f.isEmpty())
				title = f;
		} else {
			QString f = g->getSoftName();
			if(!f.isEmpty())
				title = f;
		}
		if(!_currentFile.isEmpty())
			title = QString("%1-[%2]").arg(title).arg(_currentFile);

		this->setWindowTitle(title);
	}

	void MainWindow::on_actionNew()
	{
		//		if (!_designModel)
		_signalHandler->on_actionNew();
		//		emit updateActionStatesSig();
	}

	void MainWindow::on_actionOpen()
	{
		// 如果你希望在打开新文件前提示用户保存当前画布，可以保留或修改这部分逻辑
		QString md5 = _signalHandler->getMD5();
		if(md5 != _MD5) {
			QMessageBox::StandardButton but;
			but =
				QMessageBox::warning(this, tr("Warning"), tr("Do you want to save current data ?"),
									 QMessageBox::Yes | QMessageBox::No);
			if(but == QMessageBox::Yes)
				on_actionSave(); // 调用FastCAE的保存动作，这个在之前的修改中应该已经指向CanvasModel::save()了
		}

		// 直接调用 CanvasModel 的 load 方法
		// CanvasModel::load() 应该已经在其内部处理文件对话框和加载逻辑
		if(_canvasModel) // 确保 _canvasModel 已经被正确初始化
		{
			_canvasModel->load();
		} else {
			qWarning() << "Error: _canvasModel is not initialized when trying to load.";
			QMessageBox::critical(this, tr("Error"),
								  tr("Canvas model is not available. Cannot load."));
		}
	}

	void MainWindow::on_actionSave()
	{
		// 调用 CanvasModel 的 save 方法
		// CanvasModel::save() 应该在其内部处理文件对话框（如果是第一次保存）
		// 以及将画布数据序列化到文件的逻辑
		if(_canvasModel) // 确保 _canvasModel 已经被正确初始化
		{
			_canvasModel->save();
		} else {
			qWarning() << "Error: _canvasModel is not initialized when trying to save.";
			QMessageBox::critical(this, tr("Error"),
								  tr("Canvas model is not available. Cannot save."));
		}
	}

	void MainWindow::on_actionSaveAs()
	{
		QString fillter = tr("Project file(*.diso);;Project file(*.xml)");
#ifdef Q_OS_LINUX
		fillter = tr("DISO file(*.diso);;XML file(*.xml)");
#endif
		QString		title = tr("Save project");
		QString		dir	  = Setting::BusAPI::instance()->getWorkingDir();
		//		QString filePath = QFileDialog::getSaveFileName(this, title, dir, fillter);

		QFileDialog dlg(this, title, dir, fillter);
		dlg.setAcceptMode(QFileDialog::AcceptSave);
		if(QDialog::Accepted != dlg.exec())
			return;

		QString filePath = dlg.selectedFiles().at(0);
		if(filePath.isEmpty())
			return;
#ifdef Q_OS_LINUX
		bool isproj = filePath.toLower().endsWith(".diso") || filePath.toLower().endsWith(".xml");
		if(!isproj) {
			QString suffix = dlg.selectedNameFilter();
			if(suffix.contains("diso"))
				suffix = "diso";
			else if(suffix.contains("xml"))
				suffix = "xml";
			filePath = filePath + "." + suffix;
		}
#endif

		bool empty = Geometry::GeometryData::getInstance()->isEmpty();
		if(filePath.right(3).toLower() == "xml" && !empty) {
			QMessageBox::StandardButton bt = QMessageBox::warning(
				this, tr("Warning"), tr("Geometry will be lost! still continue?"),
				QMessageBox::Yes | QMessageBox::No, QMessageBox::Yes);
			if(bt == QMessageBox::No)
				return;
		}
		if(!filePath.isEmpty()) {
			QString pycode = QString("MainWindow.saveProjectFile(\"%1\")").arg(filePath);
			Py::PythonAgent::getInstance()->submit(pycode);
		}
	}

	void MainWindow::on_importMesh()
	{
		QStringList suffixlist = IO::IOConfigure::getMeshImporters();
		// QStringList list = IO::IOConfigure::getMeshImporters();
		if(suffixlist.isEmpty()) {
			QMessageBox::warning(this, tr("Warning"), tr("The MeshPlugin is not installed !"));
			return;
		}

		QStringList meshsuffix =
			ConfigOption::ConfigOption::getInstance()->getMeshConfig()->getImportSuffix().split(
				";");
		QStringList list;

		for(QString s : meshsuffix) {
			for(int i = 0; i < suffixlist.size(); i++) {
				QString suffix = suffixlist.at(i);
				if(suffix.contains(s))
					list.append(suffix);
			}
		}

		std::sort(list.begin(), list.end());
		QString suffixes   = list.join(";;");
		QString senderName = sender()->objectName();
		int		modelID	   = -1;
		if(senderName.contains("Only INP_")) {
			suffixes = list.at(0);
			modelID	 = senderName.right(1).toInt();
		}

		QString		workDir = Setting::BusAPI::instance()->getWorkingDir();
		QFileDialog dlg(this, tr("Import Mesh"), workDir, suffixes);
		dlg.setAcceptMode(QFileDialog::AcceptOpen);
		dlg.setFileMode(QFileDialog::ExistingFile);
		if(dlg.exec() != QFileDialog::Accepted)
			return;

		QString aSuffix	 = dlg.selectedNameFilter();
		QString fileName = dlg.selectedFiles().join(",");
		if(fileName.isEmpty())
			return;
		QString pyCode = QString("MainWindow.importMesh(\"%1\",\"%2\",%3)")
							 .arg(fileName)
							 .arg(aSuffix)
							 .arg(modelID);
		Py::PythonAgent::getInstance()->submit(pyCode);
	}

	void MainWindow::on_exportGeometry()
	{
		QString						  dir = Setting::BusAPI::instance()->getWorkingDir();

		ConfigOption::GeometryConfig* geoconfig =
			ConfigOption::ConfigOption::getInstance()->getGeometryConfig();
		QString		conSuffix = geoconfig->getExportSuffix().toLower();
		QStringList sl		  = conSuffix.split(";");

		conSuffix.clear();
		for(QString s : sl) {
			conSuffix += " *." + s;
		}
		conSuffix = QString("Geometry Files(%1)").arg(conSuffix);
		QString regSuffix{};

		QString title	 = tr("Export Geometry");
		QString filename = QFileDialog::getSaveFileName(
			this, title, dir, conSuffix + regSuffix /* + ";;All Files(*.*)"*/);
		if(filename.isEmpty())
			return;

		QString pycode = QString("MainWindow.exportGeometry(\"%1\")").arg(filename);
		Py::PythonAgent::getInstance()->submit(pycode);
	}

	void MainWindow::on_exportMesh()
	{
		QStringList suffixlist = IO::IOConfigure::getMeshExporters();
		// QStringList list = IO::IOConfigure::getMeshImporters();
		if(suffixlist.isEmpty()) {
			QMessageBox::warning(this, tr("Warning"), tr("The MeshPlugin is not installed !"));
			return;
		}

		if(MeshData::MeshData::getInstance()->getKernalCount() == 0) {
			QMessageBox::warning(this, tr("Warning"), tr("No one has any grid!"));
			return;
		}

		QStringList meshsuffix =
			ConfigOption::ConfigOption::getInstance()->getMeshConfig()->getExportSuffix().split(
				";");
		QStringList list;

		for(QString s : meshsuffix) {
			for(int i = 0; i < suffixlist.size(); i++) {
				QString suffix = suffixlist.at(i);
				if(suffix.contains(s))
					list.append(suffix);
			}
		}

		std::sort(list.begin(), list.end());
		QString suffixes   = list.join(";;");
		QString senderName = sender()->objectName();
		int		modelID	   = -1;
		if(senderName.contains("Only INP_")) {
			suffixes = list.at(0);
			modelID	 = senderName.right(1).toInt();
		}
		QString		workDir = Setting::BusAPI::instance()->getWorkingDir();
		QFileDialog dlg(this, tr("Export Mesh"), workDir, suffixes);
		dlg.setAcceptMode(QFileDialog::AcceptSave);
		if(dlg.exec() != QFileDialog::FileName)
			return;

		QString aSuffix	  = dlg.selectedNameFilter();
		QString aFileName = dlg.selectedFiles().join(",");
		if(aFileName.isEmpty())
			return;
		QString pyCode = QString("MainWindow.exportMesh(\"%1\",\"%2\",%3)")
							 .arg(aFileName)
							 .arg(aSuffix)
							 .arg(modelID);
		Py::PythonAgent::getInstance()->submit(pyCode);
	}

	// 	void MainWindow::importMesh(QString fileName ,QString suffix, int modelId)
	// 	{
	// 		_signalHandler->importMesh(fileName, suffix, modelId);
	// 	}

	void MainWindow::importMeshDataset(vtkDataSet* dataset)
	{
		if(dataset == nullptr)
			return;
		MeshData::MeshKernal* k = new MeshData::MeshKernal;
		k->setMeshData(dataset);
		MeshData::MeshData::getInstance()->appendMeshKernal(k);
		_subWindowManager->openPreWindow();
		//		_subWindowManager->updatePreMeshActor();
		emit updateMeshTreeSig();
		emit updateActionStatesSig();
	}

	void MainWindow::on_importGeometry()
	{
		QString						  dir = Setting::BusAPI::instance()->getWorkingDir();
		ConfigOption::GeometryConfig* geoconfig =
			ConfigOption::ConfigOption::getInstance()->getGeometryConfig();
		QString		conSuffix = geoconfig->getImportSuffix().toLower();
		QStringList sl		  = conSuffix.split(";");
		conSuffix.clear();
		for(QString s : sl) {
			conSuffix += " *." + s;
		}
		conSuffix = QString("Geometry Files(%1)").arg(conSuffix);
		QString		regSuffix{};

		QString		title	  = tr("Import Geometry");
		QStringList filenames = QFileDialog::getOpenFileNames(
			this, title, dir, conSuffix + regSuffix /*+ ";;All Files(*.*)"*/);
		if(filenames.isEmpty())
			return;
		/*
									QString files = filenames.join(",");
									QString pycode =
		   QString("MainWindow.importGeometry(\"%1\")").arg(files);
					*/
		QStringList pyCodes;
		for(int i = 0; i < filenames.size(); i++) {
			pyCodes.append(QString("MainWindow.importGeometry(\"%1\")").arg(filenames[i]));
		}
		Py::PythonAgent::getInstance()->submit(pyCodes);
	}

	void MainWindow::importGeometry(QStringList filenames)
	{
		_subWindowManager->openPreWindow();
		if(!_signalHandler->importGeometry(filenames))
			return;
	}

	void MainWindow::exportGeometry(QString f)
	{
		if(!_signalHandler->exportGeometry(f))
			return;
		Py::PythonAgent::getInstance()->unLock();
	}

	void MainWindow::on_solidMesh()
	{
		_signalHandler->generateSolidMesh();
	}

	void MainWindow::on_surfaceMesh()
	{
		_signalHandler->generateSurfaceMesh();
	}

	void MainWindow::on_genMesh() {}

	void MainWindow::setWorkingDir()
	{
		Setting::BusAPI::instance()->setWorkingDir();
	}

	void MainWindow::on_solverManager()
	{
		SolverControl::SolverManagerDialog dlg(this);
		dlg.exec();
	}

	void MainWindow::on_solve()
	{
		bool						   showDlg = true;
		MainWidget::ProjcctSolveDialog dlg(this, showDlg);
		if(showDlg)
			dlg.exec();
	}

	void MainWindow::solveProject(int id)
	{
		bool						   showDlg = true;
		MainWidget::ProjcctSolveDialog dlg(this, showDlg, id);
		if(showDlg)
			dlg.exec();
	}

	void MainWindow::on_solveOption()
	{
		//		Setting::BusAPI::instance()->setSolverOptions();
	}

	void MainWindow::on_graphOption()
	{
		Setting::BusAPI::instance()->setGraphOptions();
	}

	void MainWindow::selectModelChanged(int model)
	{
		_ui->actionSelectOff->setChecked(false);
		//_ui->actionSelectGeoBody->setChecked(false);
		_ui->actionSelectMeshNode->setChecked(false);
		_ui->actionSelectMeshCell->setChecked(false);
		_ui->actionBoxMeshNode->setChecked(false);
		_ui->actionBoxMeshCell->setChecked(false);

		switch(model) {
			case(int)ModuleBase::SelectModel::None:
				_ui->actionSelectOff->setChecked(true);
				break;
			case(int)ModuleBase::SelectModel::MeshNode:
				_ui->actionSelectMeshNode->setChecked(true);
				break;
			case(int)ModuleBase::SelectModel::MeshCell:
				_ui->actionSelectMeshCell->setChecked(true);
				break;
			case(int)ModuleBase::SelectModel::BoxMeshNode:
				_ui->actionBoxMeshNode->setChecked(true);
				break;
			case(int)ModuleBase::SelectModel::BoxMeshCell:
				_ui->actionBoxMeshCell->setChecked(true);
				break;

			default:
				break;
		}
	}

	SubWindowManager* MainWindow::getSubWindowManager()
	{
		return _subWindowManager;
	}

	void MainWindow::on_about()
	{
		AboutDialog dlg;
		dlg.exec();
	}

	void MainWindow::on_userManual()
	{
		QString file =
			ConfigOption::ConfigOption::getInstance()->getGlobalConfig()->GetUserManual();
		QString userManulFile = QApplication::applicationDirPath() + "/../Doc/" + file;

		if(file.isEmpty()) {
			QDesktopServices::openUrl(QUrl("http://www.fastcae.com/index.php?mod=document"));
			return;
		}

		QFile f(userManulFile);
		if(!f.exists()) {
			ModuleBase::Message msg;
			msg.type	= Common::Message::Warning;
			msg.message = tr("Please make sure \" %1 \" file exist!").arg(userManulFile);
			emit printMessageToMessageWindow(msg);
		} else {
			if(!QDesktopServices::openUrl(QUrl::fromLocalFile(userManulFile))) {
				QString mess = QString(tr("%1 not exist !")).arg(file);
				QMessageBox::warning(this, QString(tr("Warning")), mess);
			}
		}
	}

	void MainWindow::setMeshDisplay()
	{
		bool showNode = _ui->actionDisplayNode->isChecked();
		bool showEdge = _ui->actionPreDisplayWireFrame->isChecked();
		bool showFace = _ui->actionDisplaySurface->isChecked();

		auto gp		  = Setting::BusAPI::instance()->getGraphOption();
		gp->isShowMeshNode(showNode);
		gp->isShowMeshEdge(showEdge);
		gp->isShowMeshFace(showFace);

		emit this->meshDisplayModeChangedSig();
	}

	void MainWindow::selectGeometryModelChanged(int m)
	{
		// bool active{true};
		_ui->actionSelectOff->setChecked(false);
		_ui->actionSelectPoint->setChecked(false);
		_ui->actionSelectCurve->setChecked(false);
		_ui->actionSelectFace->setChecked(false);
		_ui->actionSelectGeometryBody->setChecked(false);
		switch(m) {
			case(int)ModuleBase::SelectModel::None:
				_ui->actionSelectOff->setChecked(true);
				break;
			case(int)ModuleBase::SelectModel::GeometryPoint:
			case(int)ModuleBase::SelectModel::GeometryWinPoint:
				_ui->actionSelectPoint->setChecked(true);
				break;
			case(int)ModuleBase::SelectModel::GeometryCurve:
			case(int)ModuleBase::SelectModel::GeometryWinCurve:
				_ui->actionSelectCurve->setChecked(true);
				break;
			case(int)ModuleBase::SelectModel::GeometrySurface:
			case(int)ModuleBase::SelectModel::GeometryWinSurface:
				_ui->actionSelectFace->setChecked(true);
				break;
			case(int)ModuleBase::SelectModel::GeometryBody:
			case(int)ModuleBase::SelectModel::GeometryWinBody:
				_ui->actionSelectGeometryBody->setChecked(true);
				break;
				;
			default:
				break;
		}
		//		emit selectGeoActiveSig(active);
	}

	void MainWindow::setGeometryDisplay()
	{
		bool				  checkvertex = _ui->actionDisplayPoint->isChecked();
		bool				  checkcurve  = _ui->actionDisplayCurve->isChecked();
		bool				  checkface	  = _ui->actionDisplayFace->isChecked();

		Setting::GraphOption* gp		  = Setting::BusAPI::instance()->getGraphOption();
		gp->isShowGeoPoint(checkvertex);
		gp->isShowGeoEdge(checkcurve);
		gp->isShowGeoSurface(checkface);

		emit selectGeometryDisplay(checkvertex, checkcurve, checkface);
	}

	void MainWindow::updateRecentMenu()
	{
		if(_recentMenu == nullptr) {
			_recentMenu = new QMenu(tr("Recent"));
			_ui->menuFile->addMenu(_recentMenu);
		}
		_recentMenu->clear();

		if(_recentFileMapper == nullptr) {
			_recentFileMapper = new QSignalMapper;
		}
		_recentFileMapper->disconnect();
		QStringList rencentFile = Setting::BusAPI::instance()->getRencetFiles();
		for(int i = 0; i < rencentFile.size(); ++i) {
			QString	 f		= rencentFile.at(i);
			QAction* action = _recentMenu->addAction(f);
			action->setStatusTip(f);
			connect(action, SIGNAL(triggered()), _recentFileMapper, SLOT(map()));
			_recentFileMapper->setMapping(action, f);
		}
		connect(_recentFileMapper, SIGNAL(mapped(QString)), this, SLOT(openRencentFile(QString)));
	}

	void MainWindow::setActionVisible(QString objname, bool enable)
	{
		QList<QAction*> acs = this->findChildren<QAction*>();
		for(QAction* a : acs) {
			if(a->objectName().toLower() == objname.toLower()) {
				a->setVisible(enable);
				break;
			}
		}
	}

	void MainWindow::openRencentFile(QString file)
	{
		QFileInfo info(file);
		if(!info.exists()) {
			QMessageBox::warning(this, tr("Warning"), tr("File \"%1\" is not exist !"));
			return;
		}

		QString md5 = _signalHandler->getMD5();
		if(md5 != _MD5) {
			QMessageBox::StandardButton but;
			but =
				QMessageBox::warning(this, tr("Warning"), tr("Do you want to save current data ?"),
									 QMessageBox::Yes | QMessageBox::No);
			if(but == QMessageBox::Yes)
				on_actionSave();
		}
		_signalHandler->clearData(false);
		QString dir = Setting::BusAPI::instance()->getWorkingDir();

		bool	ok	= _signalHandler->openProjectFile(file);
		if(!ok)
			return;
		_subWindowManager->openPreWindow();
		_subWindowManager->updatePreActors();

		setCurrentFile(file);

		updateRecentMenu();
		emit updateActionStatesSig();
	}

	void MainWindow::keyPressEvent(QKeyEvent* e)
	{
		Q_UNUSED(e)
		qDebug() << "press";
	}

	void MainWindow::keyReleaseEvent(QKeyEvent* e)
	{
		Q_UNUSED(e)
		qDebug() << "release";
	}

	void MainWindow::showEvent(QShowEvent* e)
	{
		QMainWindow::showEvent(e);
		_signalHandler->showUserGuidence(true);
	}

	bool MainWindow::isLoadRecordScripFile()
	{
		QFile file(qApp->applicationDirPath() + "/../temp/RecordScript.py");
		if(!file.exists() || file.size() == 0)
			return false;

		QMessageBox::StandardButton result = QMessageBox::warning(
			this, tr("Do you need to load?"),
			tr("The program quit with an exception before, do you want to reload the contents?"),
			QMessageBox::Yes | QMessageBox::No, QMessageBox::Yes);

		switch(result) {
			case QMessageBox::Yes:
				Py::PythonAgent::getInstance()->execScript(file.fileName());
				break;
			case QMessageBox::No:
				QFile::remove(qApp->applicationDirPath() + "/../temp/RecordScript.py");
				break;
			default:
				break;
		}
		return true;
	}

	void MainWindow::setSketchPageVisible(bool visible)
	{
		SARibbonBar* ribbon = ribbonBar();
		if(ribbon->ribbonTabBar()->currentIndex() == 0)
			return;

		// int index = -1;
		if(visible) {
			ribbon->showContextCategory(_ui->sketch_tool_context);
			// index = ribbon->tabIndex(_ui->sketch_tool_page);
			ribbon->raiseCategory(_ui->sketch_tool_page);
		} else {
			ribbon->hideContextCategory(_ui->sketch_tool_context);
			// index = ribbon->tabIndex(_ui->geometry_page);
			ribbon->raiseCategory(_ui->sketch_tool_page);
		}
		// ribbon->setCurrentIndex(index);
		// ribbon->onCurrentRibbonTabChanged(index);
	}

	void MainWindow::changeStyleToRibbon(bool ok)
	{
		Setting::BusAPI::instance()->isUseRibbon(ok);
		bool isRibbon = this->isUseRibbon();
		if(isRibbon == ok)
			return;
		QMessageBox mbox(QMessageBox::Information, tr("Info"), tr("Restart to load the style!"));
		/*QPushButton *button1 = */
		mbox.addButton(tr("Restart later"), QMessageBox::RejectRole);
		QPushButton* button2 = mbox.addButton(tr("Restart now"), QMessageBox::YesRole);
		mbox.exec();
		if(mbox.clickedButton() == button2) {
			this->closeEvent(nullptr);
			qApp->exit(-1000);
		}
	}

	void MainWindow::setPostAnimationToolBar(bool ribbon)
	{
		_postToolBar = new Post::AnimationToolBar(this, _controlPanel->getPostTreeWidget());
		Post::RenderDirector::getInstance()->setAnimationToolBar(_postToolBar);

		if(ribbon) {
			_postToolBar->setVisible(false);
			auto rBar = this->ribbonBar();
			if(rBar == nullptr)
				return;

			auto category = rBar->categoryByName(tr("3DRender"));
			if(category == nullptr)
				return;

			auto pannel	 = category->addPannel(QString());

			auto actList = _postToolBar->actions();
			for(auto action : actList) {
				action->setEnabled(false);
				if(action->objectName() == "QWidget") {
					auto widget = _postToolBar->widgetForAction(action);
					if(widget == nullptr)
						continue;
					widget->setVisible(true);
					pannel->addLargeWidget(widget);
					continue;
				}
				pannel->addLargeAction(action);
			}
		} else {
			_postToolBar->setVisible(true);
			this->addToolBar(_postToolBar);
		}
	}

	/*void MainWindow::changeActionState(actionState state)
			{
					if (state == normalState)
					{

					}
					else if (state == customState)
					{

					}
			}*/

	void MainWindow::on_CreateSet()
	{
		MainWidget::CreateSetDialog dlg(this, _subWindowManager->getPreWindow());
		dlg.exec();
	}

	void MainWindow::on_CreateGeoComponent()
	{
		MainWidget::CreateGeoComponentDialog dlg(this, _subWindowManager->getPreWindow());
		dlg.exec();
	}

	void MainWindow::clearWidgets()
	{
		_subWindowManager->closeAllSubWindow();
		_subWindowManager->openPreWindow();
		_controlPanel->clearWidget();
	}

	void MainWindow::printMessage(Common::Message type, QString m)
	{
		ModuleBase::Message s(type, m);
		emit				printMessageToMessageWindow(s);
	}

	void MainWindow::on_SaveScript()
	{
		QString dir		  = Setting::BusAPI::instance()->getWorkingDir();
		QString suffix	  = "Python(*.py)";
		QString title	  = tr("Save Script");
		QString filenames = QFileDialog::getSaveFileName(this, title, dir, suffix);
		if(filenames.isEmpty())
			return;
		Py::PythonAgent::getInstance()->saveScript(filenames);
	}

	void MainWindow::on_ExecuateScript()
	{
		QString fillter	 = "Python(*.py)";
		QString title	 = tr("Execute Script");
		QString dir		 = Setting::BusAPI::instance()->getWorkingDir();
		QString filePath = QFileDialog::getOpenFileName(this, title, dir, fillter);
		if(filePath.isEmpty())
			return;
		bool ok = Py::PythonAgent::getInstance()->execScript(filePath);
		if(!ok)
			QMessageBox::warning(this, tr("Warning"),
								 QString(tr("%1 execute failed !")).arg(filePath));
	}

	MainWidget::ControlPanel* MainWindow::getControlPanel()
	{
		return _controlPanel;
	}

	void MainWindow::on_sketchClicked()
	{
		bool ischecked = _ui->actionCreate_Sketch->isChecked();
		if(ischecked) {
			if(!_subWindowManager->isPreWindowOpened())
				_subWindowManager->openPreWindow();

			auto dlg =
				new GeometryWidget::SketchPlanDialog(this, _subWindowManager->getPreWindow());
			dlg->show();
		} else {
			// auto p = _subWindowManager->getPreWindow();
			emit startSketchSig(false, nullptr, nullptr);
		}
	}

	void MainWindow::startSketch(bool s)
	{
		_ui->actionCreate_Sketch->setChecked(s);
		if(isUseRibbon())
			setSketchPageVisible(s);
		else {
			_ui->GeomertryFeatureToolBar->setVisible(!s);
			_ui->ChamferToolBar->setVisible(!s);
			_ui->BoolToolBar->setVisible(!s);
			_ui->FeatureOpertionToolBar->setVisible(!s);
			_ui->SketchToolBar->setVisible(s);
		}
	}

	void MainWindow::on_FilterMesh()
	{
		MainWidget::FilterMeshDialog dlg(this, _subWindowManager->getPreWindow());
		dlg.exec();
	}

	void MainWindow::on_VTKTranslation()
	{
		MainWidget::DialogVTKTransform dlg(this);
		dlg.exec();
	}

	void MainWindow::showGraphRange(double w, double h)
	{
		if(_graphRange == nullptr) {
			_graphRange = new QLabel(this);
			_ui->statusbar->addPermanentWidget(_graphRange);
		}
		QString text = QString(tr("Canvas %1mm * %2mm  ")).arg(w).arg(h);
		_graphRange->setText(text);
	}

	// 	void MainWindow::updateActionsStates()
	// 	{
	// 		_signalHandler->updateActionsStates();
	// 	}

	CustomizerHelper* MainWindow::getCustomizerHelper()
	{
		return _customizerHelper;
	}

	SignalHandler* MainWindow::getSignalHandler()
	{
		return _signalHandler;
	}

	MainWidget::MessageWindow* MainWindow::getMessageWindow()
	{
		return _messageWindow;
	}

	void MainWindow::setIcon(QString iconPath)
	{
		this->setWindowIcon(QIcon(iconPath));
		_subWindowManager->setIcon(iconPath);
	}

	QAction* MainWindow::getAction(QString& objName)
	{
		QList<QAction*> acs = this->findChildren<QAction*>();
		for(QAction* a : acs) {
			if(a->objectName().toLower() == objName.toLower())
				return a;
		}
		return nullptr;
	}

	QToolBar* MainWindow::getToolBar(QString& objName)
	{
		QList<QToolBar*> tbs = this->findChildren<QToolBar*>();
		for(auto a : tbs) {
			if(a->objectName().toLower() == objName.toLower())
				return a;
		}
		return nullptr;
	}

	QMenu* MainWindow::getMenu(QString& objName)
	{
		QList<QMenu*> mes = this->findChildren<QMenu*>();
		for(auto a : mes) {
			if(a->objectName().toLower() == objName.toLower())
				return a;
		}
		return nullptr;
	}

	QPair<QWidget*, QList<QAction*>>
	MainWindow::createWidgetAndAction(const QString& title, const QStringList& actionStrs)
	{
		QAction*						 action{};
		QList<QAction*>					 actions;
		QPair<QWidget*, QList<QAction*>> value;

		if(isUseRibbon()) {
			SARibbonCategory* page	 = ribbonBar()->addCategoryPage(title);
			// 给定制的panel添加名称
			SARibbonPannel*	  pannel = page->addPannel(QObject::tr("Customization"));
			pannel->setCanCustomize(false); // 不能编辑

			for(QString actionStr : actionStrs) {
				action = new QAction(actionStr, this);
				action->setObjectName(actionStr);
				actions.append(action);
				pannel->addLargeAction(action);
			}
			value.first = page;
		} else {
			QMenu* menu = new QMenu(title);
			for(QString actionStr : actionStrs) {
				action = new QAction(actionStr, this);
				action->setObjectName(actionStr);
				actions.append(action);
				menu->addAction(action);
			}
			value.first = menu;
		}
		value.second = actions;
		return value;
	}

	Post::AnimationToolBar* MainWindow::getAnimationToolBar()
	{
		return _postToolBar;
	}

	SARibbonActionsManager* MainWindow::getActionManager()
	{
		return m_ribbonActionMgr;
	}

	void MainWindow::replaceWithMyCanvas()
	{
		// Step 1: Remove old central widget
		QWidget* oldCentral = centralWidget();
		if(oldCentral) {
			oldCentral->deleteLater();
		}

		// --- 左侧控制面板 ---
		// --- 左侧控制面板 ---
		// 创建控制面板容器
		QWidget*	 controlPanelWidget = new QWidget(this);
		QVBoxLayout* controlLayout		= new QVBoxLayout(controlPanelWidget);
		controlLayout->setContentsMargins(5, 5, 5, 5);

		// 创建 Tab 页容器
		QTabWidget* controlTabWidget = new QTabWidget(this);
		controlTabWidget->setTabPosition(QTabWidget::North);

		// 创建文件列表 Tab 页 - 现在使用新的 FileView
		FileView* fileView = new FileView(this);				 // <<-- 重构后的行
		controlTabWidget->addTab(fileView, tr("Control Panel")); // <<-- 重构后的行

		// 添加到控制面板布局
		controlLayout->addWidget(controlTabWidget);

		// Step 2: Create Control Panel QDockWidget
		// Ensure controlPanelDock is a MainWindow member variable
		controlPanelDock = new QDockWidget(tr("Control Panel"), this);
		controlPanelDock->setWidget(controlPanelWidget);
		controlPanelDock->setObjectName("ControlPanelDock"); // For saving/restoring state
		controlPanelDock->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea
										  | Qt::BottomDockWidgetArea | Qt::TopDockWidgetArea);
		controlPanelDock->setFeatures(QDockWidget::DockWidgetClosable
									  | QDockWidget::DockWidgetMovable
									  | QDockWidget::DockWidgetFloatable);
		controlPanelDock->hide(); // Initially hidden, can be shown later

		// --- 节点管理模块 ---
		// 创建节点管理模块容器
		QWidget* nodeManagerWidget =
			new QWidget(this); // A dedicated widget for the node manager content
		QVBoxLayout* nodeManagerLayout = new QVBoxLayout(nodeManagerWidget);
		nodeManagerLayout->setContentsMargins(5, 5, 5, 5);

		// AllNodeList* nodeManager = new AllNodeList();
		// nodeManagerLayout->addWidget(nodeManager);

		auto nodeListWidget = new NodeListWidget(m_nodeModel.get());
		nodeManagerLayout->addWidget(nodeListWidget);

		// Step 3: Create Node Management QDockWidget
		// Ensure nodeManagerDock is a MainWindow member variable
		nodeManagerDock = new QDockWidget(tr("Node Management Module"), this);
		nodeManagerDock->setWidget(nodeManagerWidget);
		nodeManagerDock->setObjectName("NodeManagerDock"); // For saving/restoring state
		nodeManagerDock->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea
										 | Qt::BottomDockWidgetArea | Qt::TopDockWidgetArea);
		nodeManagerDock->setFeatures(QDockWidget::DockWidgetClosable
									 | QDockWidget::DockWidgetMovable
									 | QDockWidget::DockWidgetFloatable);
		nodeManagerDock->hide(); // Initially hidden, can be shown later

		// --- NodePropertyEditor (QDockWidget) ---
		// Step 4: Create node property editor (作为真正的 QDockWidget)
		// 确保 propertyEditor 是 MainWindow 的成员变量
		propertyEditor = new NodePropertyEditor(this);				  // 只传递父对象
		propertyEditor->setWindowTitle(tr("Node Properties Editor")); // 额外设置窗口标题
		// 允许它浮动和移动，并指定它可以停靠的区域（可以更具体，这里设置为全部）
		propertyEditor->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea
										| Qt::BottomDockWidgetArea | Qt::TopDockWidgetArea);
		propertyEditor->setFeatures(QDockWidget::DockWidgetClosable | QDockWidget::DockWidgetMovable
									| QDockWidget::DockWidgetFloatable);
		// 初始时可以隐藏
		propertyEditor->hide();

		// --- 中心画布 ---
		// Step 5: Create center canvas
		_canvasModel = new CanvasModel(this, propertyEditor); // 这里将 model 改为 _canvasModel
		NodeCanvas*	 myCanvas = new NodeCanvas(_canvasModel, this); // 使用 _canvasModel


		// --- 注册节点列表 ---
		// Step 6: Populate node list from registry
		auto		 registry = _canvasModel->getInstance();
		qDebug() << "Registry instance created at:" << registry.get();
		auto allModelNames = registry->registeredModelCreators();
		qDebug() << "Registered model names (from registry):";
		for(const auto& pair : allModelNames) {
			qDebug() << QString::fromStdString(pair.first.toStdString());
			QString modelName = QString::fromStdString(pair.first.toStdString());
			// Q_EMIT nodeManager->add_item(modelName, modelName);
			nodeListWidget->addItem(modelName, modelName);
		}

		// --- 布局 DockWidgets ---
		// Step 7: 添加并分割 DockWidgets
		// 首先，将所有 DockWidgets 添加到左侧区域
		addDockWidget(Qt::LeftDockWidgetArea, controlPanelDock);
		addDockWidget(Qt::LeftDockWidgetArea, nodeManagerDock);
		addDockWidget(Qt::LeftDockWidgetArea, propertyEditor);

		// 然后，进行垂直分割，形成上下排列的布局
		// 1. 将 controlPanelDock 和 nodeManagerDock 垂直分割
		splitDockWidget(controlPanelDock, nodeManagerDock, Qt::Vertical);
		// 2. 将 nodeManagerDock 和 propertyEditor 垂直分割
		splitDockWidget(nodeManagerDock, propertyEditor, Qt::Vertical);

		// 确保所有新的 DockWidgets 默认是可见的
		controlPanelDock->show();
		nodeManagerDock->show();
		propertyEditor->show();

		// --- 设置中央部件 ---
		// Step 8: 使用 QSplitter 组合主布局 (不再需要 QSplitter 作为中央部件的父容器)
		// myCanvas 现在直接作为中心部件
		setCentralWidget(myCanvas);

		// --- 清理旧的 DockWidgets ---
		// Step 9: Remove old ControlPanel (if exists)
		if(_controlPanel) { // Assuming _controlPanel refers to the old combined panel
			removeDockWidget(_controlPanel);
			delete _controlPanel;
			_controlPanel = nullptr;
		}
		if(_messageWindow) {
			removeDockWidget(_messageWindow);
			delete _messageWindow;
			_messageWindow = nullptr;
		}
		if(_processWindow) {
			removeDockWidget(_processWindow);
			delete _processWindow;
			_processWindow = nullptr;
		}
	}

	void MainWindow::restoreDockWidgetPositions()
	{
		// You can set default sizes/proportions if you want a specific initial layout
		// For example, if you want them to be roughly equal height initially:
		setDockNestingEnabled(true); // Ensure nesting is enabled for splitDockWidget to work

		// Add them first to ensure they are managed by QMainWindow
		addDockWidget(Qt::LeftDockWidgetArea, controlPanelDock);
		addDockWidget(Qt::LeftDockWidgetArea, nodeManagerDock);
		addDockWidget(Qt::LeftDockWidgetArea, propertyEditor);

		// Apply the splits
		splitDockWidget(controlPanelDock, nodeManagerDock, Qt::Vertical);
		splitDockWidget(nodeManagerDock, propertyEditor, Qt::Vertical);

		// Ensure they are visible
		controlPanelDock->show();
		nodeManagerDock->show();
		propertyEditor->show();

		qDebug() << "All DockWidgets restored to default split positions.";
	}
}// namespace GUI
