#include <QDebug>
#include "joysticksettingdialog.h"
#include "ui_joysticksettingdialog.h"
#include "cjoystick.h"
#include "common.h"

JoystickSettingDialog::JoystickSettingDialog(QString settingsStr, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::JoystickSettingDialog)
{
    ui->setupUi(this);
    resetUI(ui->centralWidget);
    this->setWindowFlag(Qt::FramelessWindowHint);
    this->setAttribute(Qt::WA_TranslucentBackground, true);
  //  LoadStyleSheet(this, ":/uistyle/other/ctrlBox.qss");

    widget_load(settingsStr);

    ui->testRBLabel->setPixmap(QString(""));
    ui->testLBLabel->setPixmap(QString(""));
    ui->testRTLabel->setPixmap(QString(""));
    ui->testLTLabel->setPixmap(QString(""));
    ui->testLSCLabel->setPixmap(QString(""));
    ui->testRSCLabel->setPixmap(QString(""));
    ui->testStartLabel->setPixmap(QString(""));
    ui->testBackLabel->setPixmap(QString(""));
    ui->testGuideUpLabel->setPixmap(QString(""));
    ui->testGuideLeftLabel->setPixmap(QString(""));
    ui->testGuideDownLabel->setPixmap(QString(""));
    ui->testGuideRightLabel->setPixmap(QString(""));
    ui->testYLabel->setPixmap(QString(""));
    ui->testXLabel->setPixmap(QString(""));
    ui->testALabel->setPixmap(QString(""));
    ui->testBLabel->setPixmap(QString(""));

    // 此处不能传父窗口，否则会造成子进程阻塞影响到主线程
    joystick = new CJoystick(1,1);
    connect(joystick, SIGNAL(sig_connected()), this, SLOT(connected_slot()));
    connect(joystick, SIGNAL(sig_disconnected()), this, SLOT(disconnected_slot()));
    connect(joystick, SIGNAL(sig_key(QString,int,int,int)), this, SLOT(key_slot(QString,int,int,int)));
    connect(joystick, SIGNAL(sig_key(QString,int,int,int)), this, SIGNAL(sig_key(QString,int,int,int)));

    // 测试功能，相当于模拟应用层
    customKeys = createMapKeys();
    testLeftStickCenterP = ui->testLSLabel->pos();
    testRightStickCenterP = ui->testRSLabel->pos();
}

JoystickSettingDialog::~JoystickSettingDialog()
{
    delete joystick;
    delete ui;
}
void JoystickSettingDialog::resetUI(QWidget *pWidget)
{
    if(!pWidget){
        return;
    }
    QDesktopWidget* desktopWidget = QApplication::desktop();
    //获取可用桌面大小
    QRect deskRect = desktopWidget->geometry();
    // 如果分辨率已经在1920及以上，则不需要进行处理
    if(deskRect.width() >= 1920){
        return;
    }

    //仅使用x比例，否则窗口会变形
    float scale = deskRect.width() / 1920.0;

    resizeChildrenWidget(pWidget, scale);
    pWidget->resize(pWidget->width() * scale, pWidget->height() * scale);

    this->setStyleSheet(QString("#JoystickSettingDialog{\
                                background:rgba(62,67,74,1);\
                                border:1px solid rgba(0, 0, 0, 1);\
                            }\
                            QLineEdit,QTextEdit{\
                                color: rgba(255,255,255,128);\
                                background-color: rgba(93,100,111);\
                                border-radius: 8px;\
                                padding: 0px 10px 0px 10px;\
                            }\
                            QLineEdit:focus ,QTextEdit:focus{\
                                color: rgba(255,255,255,255);\
                            }\
                            QTextEdit{\
                                padding: 5px 10px 5px 10px;\
                            }\
                            QComboBox{\
                                background-color:#5d646f;\
                                padding-left:10px;\
                                font: 12pt \"微软雅黑\";\
                                border-radius:8px;\
                                color:#ffffff;\
                            }\
                            QComboBox::drop-down{\
                                background-color:#5d646f;\
                                width:40px;\
                                border-top-right-radius:8px;\
                                border-bottom-right-radius:8px;\
                            }\
                            QComboBox::down-arrow {\
                                border-image: url(:/main_1080/resources/main_1080/控件/Thedrop-down.png);\
                                width: 30px;\
                                height: 30px;\
                            }\
                            QLabel{\
                                color: #ffffff;\
                                font: 12pt \"微软雅黑\";\
                            }"));

    this->resize(this->width()*scale,this->height()*scale);
}
void JoystickSettingDialog::resizeChildrenWidget(QWidget *pWidget,float scale)
{
    QObjectList objectList = pWidget->children();

    QPoint pt(0,0);
    for(auto object : objectList)
    {
        QString classname = object->metaObject()->className();
        if(!classname.contains("Layout")){
            auto widget = qobject_cast<QWidget*>(object);
            if(widget)
            {
                if(widget->metaObject()->className()==QStringLiteral("QWidget")){
                    resizeChildrenWidget(widget,scale);
                }else if(widget->metaObject()->className()==QStringLiteral("QTabWidget")){
                    resizeChildrenWidget(widget,scale);
                }else if(widget->metaObject()->className()==QStringLiteral("QStackedWidget")){
                    resizeChildrenWidget(widget,scale);
                }else if(widget->metaObject()->className()==QStringLiteral("QTabBar")){
                    resizeChildrenWidget(widget,scale);
                }
                pt = widget->pos();

                widget->move(QPoint(pt.x() * scale, pt.y() * scale));
                widget->resize(widget->width() * scale, widget->height() * scale);


                QFont font;
                int nIndex = widget->metaObject()->indexOfProperty("font");
                auto propertyFont = widget->metaObject()->property(nIndex);

                QVariant var =  propertyFont.read(widget);
                if(var.canConvert(QMetaType::QFont))
                {
                    font = var.value<QFont>();

                    font.setPointSizeF(font.pointSizeF() * scale);
                    propertyFont.write(widget,QVariant::fromValue(font));
                }

                QPixmap pixmap;
                nIndex = widget->metaObject()->indexOfProperty("pixmap");
                auto pixmapProp = widget->metaObject()->property(nIndex);

                var = pixmapProp.read(widget);
                if(var.canConvert(QMetaType::QPixmap))
                {
                    pixmap = var.value<QPixmap>();
                    if(!pixmap.isNull())
                    {
                        QSize sizePixmap(pixmap.size().width() * scale, pixmap.size().height() * scale);

                        pixmap =  pixmap.scaled(sizePixmap);
                        pixmapProp.write(widget,QVariant::fromValue(pixmap));
                    }
                }
            }
        }

    }
}
void JoystickSettingDialog::on_closeButton_clicked()
{
    dev.clear();
    done(QDialog::Rejected);
    close();
}

void JoystickSettingDialog::on_cancelButton_clicked()
{
    dev.clear();
    done(QDialog::Rejected);
    close();
}

void JoystickSettingDialog::on_okButton_clicked()
{
    dev.clear();
    dev = QString("%1, ").arg(ui->devsComboBox->currentText());
    dev += QString("VID=0x%1, ").arg(ui->vidLineEdit->text());
    dev += QString("PID=0x%1").arg(ui->pidLineEdit->text());
    qDebug() << dev;
    done(QDialog::Accepted);
    close();
}

/**
 * @brief JoystickSettingDialog::widget_settings
 *        按照固定顺序返回按键的映射表，用于上层保存，解析使用。
 * @return
 */
QString JoystickSettingDialog::widget_settings()
{
    QStringList settings;
    settings << QString("%1=%2").arg(ui->rbComboBox->objectName()).arg(ui->rbComboBox->currentText())
             << QString("%1=%2").arg(ui->rtComboBox->objectName()).arg(ui->rtComboBox->currentText())
             << QString("%1=%2").arg(ui->lbComboBox->objectName()).arg(ui->lbComboBox->currentText())
             << QString("%1=%2").arg(ui->ltComboBox->objectName()).arg(ui->ltComboBox->currentText())
             << QString("%1=%2").arg(ui->leftStickComboBox->objectName()).arg(ui->leftStickComboBox->currentText())
             << QString("%1=%2").arg(ui->rightStickComboBox->objectName()).arg(ui->rightStickComboBox->currentText())
             << QString("%1=%2").arg(ui->leftStickCenterComboBox->objectName()).arg(ui->leftStickCenterComboBox->currentText())
             << QString("%1=%2").arg(ui->rightStickCenterComboBox->objectName()).arg(ui->rightStickCenterComboBox->currentText())
             << QString("%1=%2").arg(ui->guideUpComboBox->objectName()).arg(ui->guideUpComboBox->currentText())
             << QString("%1=%2").arg(ui->guideLeftComboBox->objectName()).arg(ui->guideLeftComboBox->currentText())
             << QString("%1=%2").arg(ui->guideDownComboBox->objectName()).arg(ui->guideDownComboBox->currentText())
             << QString("%1=%2").arg(ui->guideRightComboBox->objectName()).arg(ui->guideRightComboBox->currentText())
             << QString("%1=%2").arg(ui->backComboBox->objectName()).arg(ui->backComboBox->currentText())
             << QString("%1=%2").arg(ui->startComboBox->objectName()).arg(ui->startComboBox->currentText())
             << QString("%1=%2").arg(ui->yComboBox->objectName()).arg(ui->yComboBox->currentText())
             << QString("%1=%2").arg(ui->xComboBox->objectName()).arg(ui->xComboBox->currentText())
             << QString("%1=%2").arg(ui->aComboBox->objectName()).arg(ui->aComboBox->currentText())
             << QString("%1=%2").arg(ui->bComboBox->objectName()).arg(ui->bComboBox->currentText())
             << QString("%1=%2").arg(ui->vidLineEdit->objectName()).arg(ui->vidLineEdit->text())
             << QString("%1=%2").arg(ui->pidLineEdit->objectName()).arg(ui->pidLineEdit->text());
    QString settingStr;
    foreach (QString item, settings) {
        settingStr += item + QString("&");
    }
    settingStr = settingStr.left(settingStr.length()-1);
    return settingStr;
}

/**
 * @brief JoystickSettingDialog::createMapKeys
 *        创建底层按键值与实际使用值的映射关系。该函数在应用层调用。
 * @return
 */
QMap<QString, QString> JoystickSettingDialog::createMapKeys()
{
    QMap<QString, QString> mapKeys;
    // mapKeys的key是CJoystick中变量Keys，value是JoystickSettingDialog中对应按键的下拉框选项
    // 如rbComboBox的下拉框选项为“变焦+”，那mapKeys["rb"]="变焦+";
    mapKeys.insert("rb", keyItems.at(ui->rbComboBox->currentIndex()));
    mapKeys.insert("rt", keyItems.at(ui->rtComboBox->currentIndex()));
    mapKeys.insert("lb", keyItems.at(ui->lbComboBox->currentIndex()));
    mapKeys.insert("lt", keyItems.at(ui->ltComboBox->currentIndex()));
    mapKeys.insert("ls", keyItems.at(ui->leftStickComboBox->currentIndex()));
    mapKeys.insert("rs", keyItems.at(ui->rightStickComboBox->currentIndex()));
    mapKeys.insert("lsc", keyItems.at(ui->leftStickCenterComboBox->currentIndex()));
    mapKeys.insert("rsc", keyItems.at(ui->rightStickCenterComboBox->currentIndex()));
    mapKeys.insert("gu", keyItems.at(ui->guideUpComboBox->currentIndex()));
    mapKeys.insert("gl", keyItems.at(ui->guideLeftComboBox->currentIndex()));
    mapKeys.insert("gd", keyItems.at(ui->guideDownComboBox->currentIndex()));
    mapKeys.insert("gr", keyItems.at(ui->guideRightComboBox->currentIndex()));
    mapKeys.insert("bk", keyItems.at(ui->backComboBox->currentIndex()));
    mapKeys.insert("st", keyItems.at(ui->startComboBox->currentIndex()));
    mapKeys.insert("y", keyItems.at(ui->yComboBox->currentIndex()));
    mapKeys.insert("x", keyItems.at(ui->xComboBox->currentIndex()));
    mapKeys.insert("a", keyItems.at(ui->aComboBox->currentIndex()));
    mapKeys.insert("b", keyItems.at(ui->bComboBox->currentIndex()));

    return mapKeys;
}

QList<int> JoystickSettingDialog::vidAndPid()
{
    QList<int> id;
    bool okVid, okPid;
    QString aa =  ui->vidLineEdit->text();
    int vid = ui->vidLineEdit->text().toInt(&okVid, 16);
    int pid = ui->pidLineEdit->text().toInt(&okPid, 16);
    if(okVid && okPid){
        return (id<<vid<<pid);
    }
    return id;
}

/**
 * @brief JoystickSettingDialog::widget_load
 *        按照固定顺序解析加载按键映射关系，与widget_settings相对应
 * @param settingsStr
 */
void JoystickSettingDialog::widget_load(QString settingsStr)
{
    keyItems << tr("----")
             << tr("复位回中")
             << tr("变焦-大")
             << tr("变焦-小")
             << tr("自动/手动 聚焦")
             << tr("聚焦-远")
             << tr("聚焦-近")
             << tr("前/后视 切换")
             << tr("除雾")
             << tr("主光+/后光+")
             << tr("主光-/后光-")
             << tr("辅光+")
             << tr("辅光-")
             << tr("小车停止")
             << tr("小车平台-升")
             << tr("小车平台-降")
             << tr("收线")
             << tr("放线")
             << tr("运动停止");



    // 加载配置参数
    ui->rbComboBox->addItems(keyItems);
    ui->rtComboBox->addItems(keyItems);
    ui->lbComboBox->addItems(keyItems);
    ui->ltComboBox->addItems(keyItems);
    ui->leftStickCenterComboBox->addItems(keyItems);
    ui->rightStickCenterComboBox->addItems(keyItems);
    ui->guideUpComboBox->addItems(keyItems);
    ui->guideLeftComboBox->addItems(keyItems);
    ui->guideDownComboBox->addItems(keyItems);
    ui->guideRightComboBox->addItems(keyItems);
    ui->backComboBox->addItems(keyItems);
    ui->startComboBox->addItems(keyItems);
    ui->yComboBox->addItems(keyItems);
    ui->xComboBox->addItems(keyItems);
    ui->aComboBox->addItems(keyItems);
    ui->bComboBox->addItems(keyItems);

    QStringList items;
    items = settingsStr.split('&');
    foreach(QString obj_text, items){
        QStringList cells = obj_text.split('=');
        if(cells.size() == 2){
            QString objName = cells.at(0);
            QString text = cells.at(1);
            if(objName.contains(QString("ComboBox"))){
                QComboBox *comboBox = this->findChild<QComboBox*>(objName);
                if(comboBox){
                    comboBox->setCurrentText(text);
                }
            }else if(objName.contains(QString("LineEdit"))){
                QLineEdit *edit = this->findChild<QLineEdit*>(objName);
                if(edit){
                    edit->setText(text);
                }
            }
        }
    }

    // 以上按键不能选择左右摇杆作为映射对象，所以在此处再加入作为总体结果，以便后续返回使用。
    keyItems << tr("机头操控")
             << tr("小车操控");
    // 设置固定，不可变
    ui->rightStickComboBox->addItems(keyItems);
    ui->leftStickComboBox->addItems(keyItems);
    ui->rightStickComboBox->setCurrentText(tr("小车操控"));
    ui->leftStickComboBox->setCurrentText(tr("机头操控"));
    ui->rightStickComboBox->setEnabled(false);
    ui->leftStickComboBox->setEnabled(false);

    // 若设置值为空，则加载默认值，默认值加载程序放在此，是因为keyItems需要执行一次填值，以便后续使用。
    if(settingsStr.isEmpty()){
       on_setDefaultButton_clicked();
    }
}

void JoystickSettingDialog::on_setDefaultButton_clicked()
{
    ui->rbComboBox->setCurrentText(QString("辅光+"));
    ui->rtComboBox->setCurrentText(QString("辅光-"));
    ui->lbComboBox->setCurrentText(QString("主光+/后光+"));
    ui->ltComboBox->setCurrentText(QString("主光-/后光-"));
    ui->leftStickCenterComboBox->setCurrentText(QString("自动/手动 聚焦"));
    ui->rightStickCenterComboBox->setCurrentText(QString("运动停止"));
    ui->leftStickComboBox->setCurrentText("机头操控");
    ui->rightStickComboBox->setCurrentText("小车操控");
    ui->guideUpComboBox->setCurrentText(QString("变焦-大"));
    ui->guideLeftComboBox->setCurrentText(QString("聚焦-近"));
    ui->guideDownComboBox->setCurrentText(QString("变焦-小"));
    ui->guideRightComboBox->setCurrentText(QString("聚焦-远"));
    ui->backComboBox->setCurrentText(QString("复位回中"));
    ui->startComboBox->setCurrentText(QString("前/后视 切换"));
    ui->yComboBox->setCurrentText(QString("小车平台-升"));
    ui->xComboBox->setCurrentText(QString("收线"));
    ui->aComboBox->setCurrentText(QString("小车平台-降"));
    ui->bComboBox->setCurrentText(QString("放线"));
}

void JoystickSettingDialog::on_searchDevButton_clicked()
{
    devsInfo = joystick->findDevs();
    ui->devsComboBox->clear();
    if(!devsInfo.isEmpty()){
        QStringList devsName;
        foreach (QString name, devsInfo) {
            devsName << name.split('&').at(0);
        }
        ui->devsComboBox->addItems(devsName);
    }
}

void JoystickSettingDialog::on_testDevButton_clicked(bool checked)
{
    if(checked){
        // 先设为弹起状态，收到连接信号时，再设为按下状态
        ui->testDevButton->setChecked(false);
        bool okVid, okPid;
        int vid = ui->vidLineEdit->text().toInt(&okVid, 16);
        int pid = ui->pidLineEdit->text().toInt(&okPid, 16);
        if(okVid && okPid){
            joystick->testStart(vid, pid);
        }
    }else{
        joystick->testStop();
        disconnected_slot();
    }
}

void JoystickSettingDialog::on_devsComboBox_currentIndexChanged(int index)
{
    if(ui->devsComboBox->count() == 0){
        ui->vidLineEdit->setText("");
        ui->pidLineEdit->setText("");
        return;
    }
    if(index < devsInfo.count()){
        QString dev = devsInfo.at(index);
        QString vid = dev.split('&').at(1);
        QString pid = dev.split('&').at(2);
        ui->vidLineEdit->setText(vid);
        ui->pidLineEdit->setText(pid);
    }
}

void JoystickSettingDialog::connected_slot()
{
    ui->testDevButton->setText(tr("停 止"));
    ui->testDevButton->setChecked(true);
}

void JoystickSettingDialog::disconnected_slot()
{
    ui->testDevButton->setText(tr("测 试"));
    ui->testDevButton->setChecked(false);
}

void JoystickSettingDialog::key_slot(QString key, int val1, int val2, int val3)
{
    /*
    // 基本框架
    QString value = customKeys.value(key, "----");
    if(value == QString("----")){
        return;
    }
    if(value == QString("复位回中")){
    }else if(value == QString("变焦-大")){
    }else if(value == QString("变焦-小")){
    }else if(value == QString("自动/手动 聚焦")){
    }else if(value == QString("聚焦-远")){
    }else if(value == QString("聚焦-近")){
    }else if(value == QString("前/后视 切换")){
    }else if(value == QString("除雾")){
    }else if(value == QString("主光+")){
    }else if(value == QString("主光-")){
    }else if(value == QString("辅光+")){
    }else if(value == QString("辅光-")){
    }else if(value == QString("小车停止")){
    }else if(value == QString("小车平台-升")){
    }else if(value == QString("小车平台-降")){
    }else if(value == QString("收线")){
    }else if(value == QString("放线")){
    }else if(value == QString("机头操控")){
    }else if(value == QString("小车操控")){
    }
    */

    // 测试功能，非基本框架
    QPixmap pix(":/ImageResources/joystick/测试键.png");
    QPixmap emptyPix("");

    if(key == QString("rb")){
        if(val1 == 0){
            ui->testRBLabel->setPixmap(emptyPix);
        }else if(val1 == 1){
            ui->testRBLabel->setPixmap(pix);
        }
    }else if(key == QString("lb")){
        if(val1 == 0){
            ui->testLBLabel->setPixmap(emptyPix);
        }else if(val1 == 1){
            ui->testLBLabel->setPixmap(pix);
        }
    }else if(key == QString("rt")){
        if(val1 == 0){
            ui->testRTLabel->setPixmap(emptyPix);
        }else if(val1 == 1){
            ui->testRTLabel->setPixmap(pix);
        }
    }else if(key == QString("lt")){
        if(val1 == 0){
            ui->testLTLabel->setPixmap(emptyPix);
        }else if(val1 == 1){
            ui->testLTLabel->setPixmap(pix);
        }
    }else if(key == QString("ls")){
        float x = (val1-128)*17.68/128;
        float y = (val2-128)*17.68/128;
        ui->testLSLabel->setGeometry(testLeftStickCenterP.x()+x, testLeftStickCenterP.y()+y, ui->testLSLabel->width(), ui->testLSLabel->height());
    }else if(key == QString("rs")){
        float x = (val1-128)*17.68/128;
        float y = (val2-128)*17.68/128;
        ui->testRSLabel->setGeometry(testRightStickCenterP.x()+x, testRightStickCenterP.y()+y, ui->testRSLabel->width(), ui->testRSLabel->height());
    }else if(key == QString("lsc")){
        if(val1 == 0){
            ui->testLSCLabel->setPixmap(emptyPix);
        }else if(val1 == 1){
            ui->testLSCLabel->setPixmap(pix);
        }
    }else if(key == QString("rsc")){
        if(val1 == 0){
            ui->testRSCLabel->setPixmap(emptyPix);
        }else if(val1 == 1){
            ui->testRSCLabel->setPixmap(pix);
        }
    }else if(key == QString("bk")){
        if(val1 == 0){
            ui->testBackLabel->setPixmap(emptyPix);
        }else if(val1 == 1){
            ui->testBackLabel->setPixmap(pix);
        }
    }else if(key == QString("gu")){
        if(val1 == 0){
            ui->testGuideUpLabel->setPixmap(emptyPix);
        }else if(val1 == 1){
            ui->testGuideUpLabel->setPixmap(pix);
        }
    }else if(key == QString("gd")){
        if(val1 == 0){
            ui->testGuideDownLabel->setPixmap(emptyPix);
        }else if(val1 == 1){
            ui->testGuideDownLabel->setPixmap(pix);
        }
    }else if(key == QString("gl")){
        if(val1 == 0){
            ui->testGuideLeftLabel->setPixmap(emptyPix);
        }else if(val1 == 1){
            ui->testGuideLeftLabel->setPixmap(pix);
        }
    }else if(key == QString("gr")){
        if(val1 == 0){
            ui->testGuideRightLabel->setPixmap(emptyPix);
        }else if(val1 == 1){
            ui->testGuideRightLabel->setPixmap(pix);
        }
    }else if(key == QString("st")){
        if(val1 == 0){
            ui->testStartLabel->setPixmap(emptyPix);
        }else if(val1 == 1){
            ui->testStartLabel->setPixmap(pix);
        }
    }else if(key == QString("y")){
        if(val1 == 0){
            ui->testYLabel->setPixmap(emptyPix);
        }else if(val1 == 1){
            ui->testYLabel->setPixmap(pix);
        }
    }else if(key == QString("x")){
        if(val1 == 0){
            ui->testXLabel->setPixmap(emptyPix);
        }else if(val1 == 1){
            ui->testXLabel->setPixmap(pix);
        }
    }else if(key == QString("a")){
        if(val1 == 0){
            ui->testALabel->setPixmap(emptyPix);
        }else if(val1 == 1){
            ui->testALabel->setPixmap(pix);
        }
    }else if(key == QString("b")){
        if(val1 == 0){
            ui->testBLabel->setPixmap(emptyPix);
        }else if(val1 == 1){
            ui->testBLabel->setPixmap(pix);
        }
    }
}

