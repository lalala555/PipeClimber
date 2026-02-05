#include "bugitem.h"
#include "ui_bugitem.h"
#include "common.h"
#include "QtMath"
#include <QDateTime>
#include <QDebug>

BugItem::BugItem(QString &imagepath,QString &dirpath,QMap<QString,Srod::PipeVideo::Bug> &DefectInfo,QWidget *parent) :
    QWidget(parent),
    ui(new Ui::BugItem)
{
    checkstate = true;
    ui->setupUi(this);
    LoadStyleSheet(this, ":/uistyle/media/bugitem.qss");
    m_currentpath = imagepath;
    m_dirpath = dirpath;
    m_DefectInfo = DefectInfo;
    m_distance= 0;
    m_remark = "";

    m_BugInfo = m_DefectInfo.value(m_currentpath);
    QRegExpValidator* NumRule = new QRegExpValidator(QRegExp("^(0?[1-9]|1[0-2])$"), this);
    QRegExpValidator* wordRule = new QRegExpValidator(QRegExp("[a-zA-Z0-9.@#%+*/,':!&()_+-=]+$"), this);
    QDoubleValidator* decimalRule = new QDoubleValidator(-9999.999, 99999.999, 3, this);
    ui->PipesegmentVal->setValidator(wordRule);
    ui->DistanceVal_en->setValidator(decimalRule);
    ui->TimeVal_en->setValidator(wordRule);
    ui->ClockVal1->setValidator(NumRule);
    ui->ClockVal2->setValidator(NumRule);
    ui->DefectlengthVal_en->setValidator(decimalRule);
    ui->NoBtn->hide();
    ui->ManholeBtn->hide();
    ui->LateralBtn->hide();

    m_PosWidget = new PainterWidget(PainterType::PAINTER_TYPE_POSITION, this);
    m_PosWidget->setGeometry(1300, 280, 134, 140);

    m_PosWidget->raise();
    m_PosWidget->setVisible(false);
    ui->ClockBgLab_en->setVisible(false);
    ui->ClockSwitchLab->setAttribute(Qt::WA_Hover, true);
    ui->ClockSwitchLab->installEventFilter(this);

     InitData();
    ui->NodefectBtn->setChecked(true);
    InitText(&m_BugInfo);
}

BugItem::~BugItem()
{
    delete ui;
}

bool BugItem::eventFilter(QObject *obj, QEvent *event)
{
    if(obj == ui->ClockSwitchLab)
    {
        if(event->type() == QEvent::HoverEnter)
        {
            ui->ClockBgLab_en->setVisible(true);
            m_PosWidget->SetPosition(ui->ClockVal1->text().toInt(), ui->ClockVal2->text().toInt());
            m_PosWidget->setVisible(true);
            return true;
        }
        else if(event->type() == QEvent::HoverLeave)
        {
            if(ui->ClockBgLab_en->isVisible())
                ui->ClockBgLab_en->setVisible(false);
            if(m_PosWidget->isVisible())
                m_PosWidget->setVisible(false);
            return true;
        }
    }
    return false;
}


void BugItem::InitText(Srod::PipeVideo::Bug *p_bugInfo)
{
    ui->FilepathVal_en->setText(m_dirpath);
    ui->FilenameVal_en->setText(m_currentpath);
  //  ui->label->setPixmap(QPixmap(m_dirpath + "/" + m_currentpath));
   // ui->label->setScaledContents(true);
    ui->PipesegmentVal->setText(p_bugInfo->pipenumber().c_str());
    QString asa =   QString::number(p_bugInfo->distance(), 'f', 2);
    ui->DistanceVal_en->setText(QString::number(p_bugInfo->distance(), 'f', 2));
    m_distance= p_bugInfo->distance();
    ui->TimeVal_en->setText(GetStringTime(p_bugInfo->time_in_video()));
    if(p_bugInfo->type() == "None")
    {
        ui->NodefectBtn->setChecked(true);
        return;
    }
    else if(p_bugInfo->type() == "Mainline")
    {
        ui->NodefectBtn->setChecked(false);
        ui->MainlineBtn->setChecked(true);

    }
    else if(p_bugInfo->type() == "Manhole")
    {
        ui->NodefectBtn->setChecked(false);
        ui->ManholeBtn->setChecked(true);
    }
    else if(p_bugInfo->type() == "Lateral")
    {
        ui->NodefectBtn->setChecked(false);
        ui->LateralBtn->setChecked(true);
    }
    ui->DefectgroupsCBox->setCurrentIndex(ui->DefectgroupsCBox->findText(p_bugInfo->bug_groups().c_str()));
    ui->DefectcodeCBox->setCurrentIndex(ui->DefectcodeCBox->findText(p_bugInfo->bug_code().c_str()));
    ui->SubcodeCBox->setCurrentIndex(ui->SubcodeCBox->findText(p_bugInfo->sub_code().c_str()));
    int BugPos = p_bugInfo->clock_description();
    int stopPos = BugPos % 100;
    int startPos = (BugPos - stopPos) / 100;
    ui->ClockVal1->setText(QString::number(startPos));
    ui->ClockVal2->setText(QString::number(stopPos));
    ui->DefectlengthVal_en->setText(QString::number(p_bugInfo->length(), 'f', 2));
    ui->DefectremarkVal->setPlainText(p_bugInfo->remark().c_str());
    m_remark = p_bugInfo->remark().c_str();
    ui->FilenameVal_en->setToolTip(ui->FilenameVal_en->text());
    ui->FilepathVal_en->setToolTip(ui->FilepathVal_en->text());
}

void BugItem::on_DefectremarkVal_textChanged()
{
    if(ui->DefectremarkVal->toPlainText().count() > 400)
    {
        QString temp = ui->DefectremarkVal->toPlainText();
        temp.chop(ui->DefectremarkVal->toPlainText().count() - 400);
        ui->DefectremarkVal->setPlainText(temp);
        QTextCursor cursor = ui->DefectremarkVal->textCursor();
        cursor.movePosition(QTextCursor::End);
        ui->DefectremarkVal->setTextCursor(cursor);
    }
}

void BugItem::on_NodefectBtn_stateChanged(int arg1)
{
    if(arg1 == 0)
    {
        ui->MainlineBtn->setEnabled(true);
        ui->ManholeBtn->setEnabled(true);
        ui->LateralBtn->setEnabled(true);
        ui->DefectgroupsCBox->setEnabled(true);
        ui->DefectcodeCBox->setEnabled(true);
        ui->SubcodeCBox->setEnabled(true);
        ui->MainlineBtn->setChecked(true);
        on_MainlineBtn_clicked(true);
    }
    else if(arg1 == 2)
    {
        ui->NoBtn->setChecked(true);
        ui->DefectgroupsCBox->clear();
        ui->DefectcodeCBox->setCurrentIndex(-1);
        ui->SubcodeCBox->setCurrentIndex(-1);
        ui->DefectcodeVal->clear();
        ui->SubcodeVal->clear();
        ui->MainlineBtn->setEnabled(false);
        ui->ManholeBtn->setEnabled(false);
        ui->LateralBtn->setEnabled(false);
        ui->DefectgroupsCBox->setEnabled(false);
        ui->DefectcodeCBox->setEnabled(false);
        ui->SubcodeCBox->setEnabled(false);
    }
}

void BugItem::on_MainlineBtn_clicked(bool checked)
{
    if(checked)
    {
        if(ui->DefectgroupsCBox->count() < 5)
        {
             ui->DefectgroupsCBox->clear();
             for(int i = 0; i < m_DefectGroups.count(); i++)
             {
                ui->DefectgroupsCBox->addItem(m_DefectGroups.at(i));
             }
        }
        ui->DefectgroupsCBox->setCurrentIndex(0);
        ui->DefectcodeCBox->setCurrentIndex(0);
        ui->SubcodeCBox->setCurrentIndex(0);
    }
}

void BugItem::on_ManholeBtn_clicked(bool checked)
{
    if(checked)
    {
        if(ui->DefectgroupsCBox->count() != 1)
        {
             ui->DefectgroupsCBox->clear();
             ui->DefectgroupsCBox->addItem(m_DefectGroups.last());
        }
        ui->DefectgroupsCBox->setCurrentIndex(0);
        ui->DefectcodeCBox->setCurrentIndex(0);
        ui->SubcodeCBox->setCurrentIndex(0);
    }
}

void BugItem::on_LateralBtn_clicked(bool checked)
{
    if(checked)
    {
        if(ui->DefectgroupsCBox->count() < m_DefectGroups.count())
        {
             ui->DefectgroupsCBox->clear();
             for(int i = 0; i < m_DefectGroups.count(); i++)
             {
                ui->DefectgroupsCBox->addItem(m_DefectGroups.at(i));
             }
        }
        ui->DefectgroupsCBox->setCurrentIndex(0);
        ui->DefectcodeCBox->setCurrentIndex(0);
        ui->SubcodeCBox->setCurrentIndex(0);
    }
}

void BugItem::InitData()
{
    //最新标准
    m_DefectGroups.append("Structural");
    m_DefectGroups.append("Operation and Maintenance");
    m_DefectGroups.append("Construction Features");
    m_DefectGroups.append("Miscellaneous Features");

    //Defect Coding
    m_DefectCode.append("CRACK");
    m_DefectCode.append("FRACTURE");
    m_DefectCode.append("BROKEN");
    m_DefectCode.append("HOLE");
    m_DefectCode.append("DEFORMED");
    m_DefectCode.append("COLLAPSE");
    m_DefectCode.append("JOINT");
    m_DefectCode.append("SURFACE DAMAGE");
    m_DefectCode.append("LINING FEATURES");
    m_DefectCode.append("WELD FAILURE");
    m_DefectCode.append("POINT REPAIR");
    m_DefectCode.append("BRICKWORK");
    m_DefectCode.append("DEPOSITS");
    m_DefectCode.append("ROOTS");
    m_DefectCode.append("INFILTRATION");
    m_DefectCode.append("OBSTACLES/OBSTRUCTIONS");
    m_DefectCode.append("VERMIN");
    m_DefectCode.append("GROUT TEST & SEAL");
    m_DefectCode.append("TAP");
    m_DefectCode.append("INTRUDING SEALING MATERIAL");
    m_DefectCode.append("LINE");
    m_DefectCode.append("ACCESS POINT");
    m_DefectCode.append("MISCELLANEOUS FEATURES");

    m_DefectCodeSimple.append("C");
    m_DefectCodeSimple.append("F");
    m_DefectCodeSimple.append("B");
    m_DefectCodeSimple.append("H");
    m_DefectCodeSimple.append("D");
    m_DefectCodeSimple.append("X");
    m_DefectCodeSimple.append("J");
    m_DefectCodeSimple.append("S");
    m_DefectCodeSimple.append("LF");
    m_DefectCodeSimple.append("WF");
    m_DefectCodeSimple.append("RP");
    m_DefectCodeSimple.append(" ");
    m_DefectCodeSimple.append("D");
    m_DefectCodeSimple.append("R");
    m_DefectCodeSimple.append("I");
    m_DefectCodeSimple.append("OB");
    m_DefectCodeSimple.append("V");
    m_DefectCodeSimple.append("G");
    m_DefectCodeSimple.append("T");
    m_DefectCodeSimple.append("IS");
    m_DefectCodeSimple.append("L");
    m_DefectCodeSimple.append("A");
    m_DefectCodeSimple.append("M");

    m_DefectSubcode.append("Longitudinal"); //5
    m_DefectSubcode.append("Circumferential");
    m_DefectSubcode.append("Multiple");
    m_DefectSubcode.append("Spiral");
    m_DefectSubcode.append("Hinge");

    m_DefectSubcode.append("Longitudinal"); //5
    m_DefectSubcode.append("Circumferential");
    m_DefectSubcode.append("Multiple");
    m_DefectSubcode.append("Spiral");
    m_DefectSubcode.append("Hinge");

    m_DefectSubcode.append("Soil Visible");
    m_DefectSubcode.append("Void Visible");

    m_DefectSubcode.append("Soil Visible");
    m_DefectSubcode.append("Void Visible");

    m_DefectSubcode.append("Rigid"); //7
    m_DefectSubcode.append("Flexible Bulging Round");
    m_DefectSubcode.append("Flexible Bulging Inv.Curv.");
    m_DefectSubcode.append("Flexible Creasing");
    m_DefectSubcode.append("Flexible Elliptical");
    m_DefectSubcode.append("Brick Bulging Round");
    m_DefectSubcode.append("Brick Bulging Inv.Curv");

    m_DefectSubcode.append(""); //x

     m_DefectSubcode.append("Offset Small"); //12
     m_DefectSubcode.append("Offset Medium");
     m_DefectSubcode.append("Offset Large");
     m_DefectSubcode.append("Offset Small Defect");
     m_DefectSubcode.append("Offset Medium Defect");
     m_DefectSubcode.append("Offset Large Defect");
     m_DefectSubcode.append("Separation Small");
     m_DefectSubcode.append("Separation Medium");
     m_DefectSubcode.append("Separation Large");
     m_DefectSubcode.append("Angular Small");
     m_DefectSubcode.append("Angular Medium");
     m_DefectSubcode.append("Angular Large");

     m_DefectSubcode.append("Roughness Increased"); //12
     m_DefectSubcode.append("Aggregate Visible");
     m_DefectSubcode.append("Aggregate Projecting");
     m_DefectSubcode.append("Aggregate Missing");
     m_DefectSubcode.append("Reinforcement Visible");
     m_DefectSubcode.append("Reinforcement Projecting");
     m_DefectSubcode.append("Reinforcement Corroded");
     m_DefectSubcode.append("Missing Wall");
     m_DefectSubcode.append("Surface Spalling");
     m_DefectSubcode.append("Surface Spalling Coating");
     m_DefectSubcode.append("Chemical Attack");
     m_DefectSubcode.append("Other");

     m_DefectSubcode.append("Abandoned Connection"); //13
     m_DefectSubcode.append("Annular Space");
     m_DefectSubcode.append("Blistered Lining");
     m_DefectSubcode.append("Service Cut Shifted");
     m_DefectSubcode.append("Detached");
     m_DefectSubcode.append("Discoloration");
     m_DefectSubcode.append("Defective End");
     m_DefectSubcode.append("Delamination");
     m_DefectSubcode.append("Overcut Service");
     m_DefectSubcode.append("Resin Slug");
     m_DefectSubcode.append("Undercut Service");
     m_DefectSubcode.append("Wrinkled");
     m_DefectSubcode.append("Other");

     //WF
     m_DefectSubcode.append("Longitudinal");
     m_DefectSubcode.append("Circumferential");
     m_DefectSubcode.append("Multiple");
     m_DefectSubcode.append("Spiral");
     m_DefectSubcode.append("Other");

     m_DefectSubcode.append("Liner");
     m_DefectSubcode.append("Liner Defective");
     m_DefectSubcode.append("Patch");
     m_DefectSubcode.append("Patch Defective");
     m_DefectSubcode.append("Replacement");
     m_DefectSubcode.append("Replacement Defective");
     m_DefectSubcode.append("Other");
     m_DefectSubcode.append("Other Defective");

     m_DefectSubcode.append("Displaced");
     m_DefectSubcode.append("Missing");
     m_DefectSubcode.append("Dropped Invert");
     m_DefectSubcode.append("Mortar Missing Small");
     m_DefectSubcode.append("Mortar Missing Medium");
     m_DefectSubcode.append("Mortar Missing Large");

     m_DefectSubcode.append("Attached Encrustation");
     m_DefectSubcode.append("Attached Grease");
     m_DefectSubcode.append("Attached Ragging");
     m_DefectSubcode.append("Attached Other");
     m_DefectSubcode.append("Settled Fine");
     m_DefectSubcode.append("Settled Gravel");
     m_DefectSubcode.append("Settled Hard/Compacted");
     m_DefectSubcode.append("Settled Other");
     m_DefectSubcode.append("Ingress Fine");
     m_DefectSubcode.append("Ingress Gravell");
     m_DefectSubcode.append("Ingress Other");

     m_DefectSubcode.append("Fine Barrel");  //16
     m_DefectSubcode.append("Fine Lateral");
     m_DefectSubcode.append("Fine Connection");
     m_DefectSubcode.append("Fine Joint");
     m_DefectSubcode.append("Medium Barrel");
     m_DefectSubcode.append("Medium Lateral");
     m_DefectSubcode.append("Medium Connection");
     m_DefectSubcode.append("Medium Joint");
     m_DefectSubcode.append("Ball Barrel");
     m_DefectSubcode.append("Ball Lateral");
     m_DefectSubcode.append("Ball Connection");
     m_DefectSubcode.append("Ball Joint");
     m_DefectSubcode.append("Tap Barrel");
     m_DefectSubcode.append("Tap Lateral");
     m_DefectSubcode.append("Tap Connection");
     m_DefectSubcode.append("Tap Joint");

     m_DefectSubcode.append("Stain");  //25
     m_DefectSubcode.append("Stain Barrel");
     m_DefectSubcode.append("Stain Lateral");
     m_DefectSubcode.append("Stain Connection");
     m_DefectSubcode.append("Stain Joint");
     m_DefectSubcode.append("Weeper");
     m_DefectSubcode.append("Weeper Barrel");
     m_DefectSubcode.append("Weeper Lateral");
     m_DefectSubcode.append("Weeper Connection");
     m_DefectSubcode.append("Weeper Joint");
     m_DefectSubcode.append("Dripper");
     m_DefectSubcode.append("Dripper Barrel");
     m_DefectSubcode.append("Dripper Lateral");
     m_DefectSubcode.append("Dripper Connection");
     m_DefectSubcode.append("Dripper Joint");
     m_DefectSubcode.append("Runner");
     m_DefectSubcode.append("Runner Barrel");
     m_DefectSubcode.append("Runner Lateral");
     m_DefectSubcode.append("Runner Connection");
     m_DefectSubcode.append("Runner Joint");
     m_DefectSubcode.append("Gusher");
     m_DefectSubcode.append("Gusher Barrell");
     m_DefectSubcode.append("Gusher Lateral");
     m_DefectSubcode.append("Gusher Connection");
     m_DefectSubcode.append("Gusher Joint");


     m_DefectSubcode.append("Brick or Masonry");  //10
     m_DefectSubcode.append("Object Thru Connection");
     m_DefectSubcode.append("Object Protruding Thru Wall");
     m_DefectSubcode.append("Object in Joint");
     m_DefectSubcode.append("Pipe Material in Invert");
     m_DefectSubcode.append("Construction Debris");
     m_DefectSubcode.append("External Pipe Cable");
     m_DefectSubcode.append("Rocks");
     m_DefectSubcode.append("Built into Structure");
     m_DefectSubcode.append("Other");

     m_DefectSubcode.append("Rat"); //3
     m_DefectSubcode.append("Cockroach");
     m_DefectSubcode.append("Other");

     m_DefectSubcode.append("Test Passed");  //10
     m_DefectSubcode.append("Test Passed Joint");
     m_DefectSubcode.append("Test Passed Lateral");
     m_DefectSubcode.append("Test Failed");
     m_DefectSubcode.append("Test Failed Joint");
     m_DefectSubcode.append("Test Failed Lateral");
     m_DefectSubcode.append("Test Unable");
     m_DefectSubcode.append("Test Unable Joint");
     m_DefectSubcode.append("Test Unable Lateral");
     m_DefectSubcode.append("Test Location");

     m_DefectSubcode.append("Break-In/Hammer");  //24
     m_DefectSubcode.append("Break-In/Hammer Intruding");
     m_DefectSubcode.append("Break-In/Hammer Defective");
     m_DefectSubcode.append("Break-In/Hammer Capped");
     m_DefectSubcode.append("Break-In/Hammer Active");
     m_DefectSubcode.append("Break-In/Hammer Abandoned");
     m_DefectSubcode.append("Factory Made");
     m_DefectSubcode.append("Factory Made Intruding");
     m_DefectSubcode.append("Factory Made Defective");
     m_DefectSubcode.append("Factory Made Capped");
     m_DefectSubcode.append("Factory Made Active");
     m_DefectSubcode.append("Factory Made Abandoned");
     m_DefectSubcode.append("Rehabilitated");
     m_DefectSubcode.append("Rehabilitated Intruding");
     m_DefectSubcode.append("Rehabilitated Defective");
     m_DefectSubcode.append("Rehabilitated Capped");
     m_DefectSubcode.append("Rehabilitated Active");
     m_DefectSubcode.append("Rehabilitated Abandoned");
     m_DefectSubcode.append("Saddle");
     m_DefectSubcode.append("Saddle Intruding");
     m_DefectSubcode.append("Saddle Defective");
     m_DefectSubcode.append("Saddle Capped");
     m_DefectSubcode.append("Saddle Active");
     m_DefectSubcode.append("Saddle Abandoned");

     m_DefectSubcode.append("Sealing Ring"); //6
     m_DefectSubcode.append("Sealing Ring Broken");
     m_DefectSubcode.append("Sealing Ring Hanging");
     m_DefectSubcode.append("Sealing Ring Loose");
     m_DefectSubcode.append("Grout");
     m_DefectSubcode.append("Other");

     m_DefectSubcode.append("Down"); //8
     m_DefectSubcode.append("Left");
     m_DefectSubcode.append("Left/Down");
     m_DefectSubcode.append("Left/Up");
     m_DefectSubcode.append("Right");
     m_DefectSubcode.append("Right/Up");
     m_DefectSubcode.append("Right/Down");
     m_DefectSubcode.append("Up");

     m_DefectSubcode.append("Catch Basin");  //15
     m_DefectSubcode.append("Cleanout");
     m_DefectSubcode.append("Cleanout Mainline");
     m_DefectSubcode.append("Cleanout Property");
     m_DefectSubcode.append("Cleanout House");
     m_DefectSubcode.append("Discharge Point");
     m_DefectSubcode.append("End of Pipe");
     m_DefectSubcode.append("Junction Box");
     m_DefectSubcode.append("Meter");
     m_DefectSubcode.append("Manhole");
     m_DefectSubcode.append("Other Structure");
     m_DefectSubcode.append("Tee Connection");
     m_DefectSubcode.append("Wastewater Access");
     m_DefectSubcode.append("Wetwell");
     m_DefectSubcode.append("Other");

     m_DefectSubcode.append("Camera Underwater");  //15
     m_DefectSubcode.append("General Observation");
     m_DefectSubcode.append("General Photograph");
     m_DefectSubcode.append("Joint Length");
     m_DefectSubcode.append("Lining Change");
     m_DefectSubcode.append("Material Change");
     m_DefectSubcode.append("Shape/Size Change");
     m_DefectSubcode.append("Survey Abandoned");
     m_DefectSubcode.append("Water Level");
     m_DefectSubcode.append("Water Level Sag");
     m_DefectSubcode.append("Water Mark");
     m_DefectSubcode.append("Dye Test");
     m_DefectSubcode.append("Dye Test Dye Visible");
     m_DefectSubcode.append("Dye Test Not Visible ");

     m_DefectSubcodeSimple.append("CL");
     m_DefectSubcodeSimple.append("CC");
     m_DefectSubcodeSimple.append("CM");
     m_DefectSubcodeSimple.append("CS");
     m_DefectSubcodeSimple.append("CH");
     m_DefectSubcodeSimple.append("FL");
     m_DefectSubcodeSimple.append("FC");
     m_DefectSubcodeSimple.append("FM");
     m_DefectSubcodeSimple.append("FS");
     m_DefectSubcodeSimple.append("FH");
     m_DefectSubcodeSimple.append("BSV");
     m_DefectSubcodeSimple.append("BVV");
     m_DefectSubcodeSimple.append("HSV");
     m_DefectSubcodeSimple.append("HVV");
     m_DefectSubcodeSimple.append("DR");
     m_DefectSubcodeSimple.append("DFBR");
     m_DefectSubcodeSimple.append("DFBI");
     m_DefectSubcodeSimple.append("DFC");
     m_DefectSubcodeSimple.append("DFE");
     m_DefectSubcodeSimple.append("DTBR");
     m_DefectSubcodeSimple.append("DTBI");
     m_DefectSubcodeSimple.append("X");
     m_DefectSubcodeSimple.append("JOS");
     m_DefectSubcodeSimple.append("JOM");
     m_DefectSubcodeSimple.append("JOL");
     m_DefectSubcodeSimple.append("JOSD");
     m_DefectSubcodeSimple.append("JOMD");
     m_DefectSubcodeSimple.append("JOLD");
     m_DefectSubcodeSimple.append("JSS");
     m_DefectSubcodeSimple.append("JSM");
     m_DefectSubcodeSimple.append("JSL");
     m_DefectSubcodeSimple.append("JAS");
     m_DefectSubcodeSimple.append("JAM");
     m_DefectSubcodeSimple.append("JAL");
     m_DefectSubcodeSimple.append("SRI");
     m_DefectSubcodeSimple.append("SAV");
     m_DefectSubcodeSimple.append("SAP");
     m_DefectSubcodeSimple.append("SAM");
     m_DefectSubcodeSimple.append("SRV");
     m_DefectSubcodeSimple.append("SRP");
     m_DefectSubcodeSimple.append("SRC");
     m_DefectSubcodeSimple.append("SMW");
     m_DefectSubcodeSimple.append("SSS");

     m_DefectSubcodeSimple.append("SSC");
     m_DefectSubcodeSimple.append("SCP");
     m_DefectSubcodeSimple.append("SZ");
     m_DefectSubcodeSimple.append("LFAC");
     m_DefectSubcodeSimple.append("LFAS");
     m_DefectSubcodeSimple.append("LFB");
     m_DefectSubcodeSimple.append("LFCS");
     m_DefectSubcodeSimple.append("LFD");
     m_DefectSubcodeSimple.append("LFDC");
     m_DefectSubcodeSimple.append("LFDE");
     m_DefectSubcodeSimple.append("LFDL");
     m_DefectSubcodeSimple.append("LFOC");
     m_DefectSubcodeSimple.append("LFRS");
     m_DefectSubcodeSimple.append("LFUC");
     m_DefectSubcodeSimple.append("LFW");
     m_DefectSubcodeSimple.append("LFZ");
     m_DefectSubcodeSimple.append("WFL");
     m_DefectSubcodeSimple.append("WFC");
     m_DefectSubcodeSimple.append("WFM");
     m_DefectSubcodeSimple.append("WFS");
     m_DefectSubcodeSimple.append("WFZ");
     m_DefectSubcodeSimple.append("RPL");
     m_DefectSubcodeSimple.append("RPLD");
     m_DefectSubcodeSimple.append("RPP");
     m_DefectSubcodeSimple.append("RPPD");
     m_DefectSubcodeSimple.append("RPR");
     m_DefectSubcodeSimple.append("RPRD");
     m_DefectSubcodeSimple.append("RPZ");
     m_DefectSubcodeSimple.append("RPZD");
     m_DefectSubcodeSimple.append("DB");
     m_DefectSubcodeSimple.append("MB");
     m_DefectSubcodeSimple.append("DI");
     m_DefectSubcodeSimple.append("MMS");
     m_DefectSubcodeSimple.append("MMM");
     m_DefectSubcodeSimple.append("MML");
     m_DefectSubcodeSimple.append("DAE");
     m_DefectSubcodeSimple.append("DAGS");
     m_DefectSubcodeSimple.append("DAR");
     m_DefectSubcodeSimple.append("DAZ");
     m_DefectSubcodeSimple.append("DSF");
     m_DefectSubcodeSimple.append("DSGV");
     m_DefectSubcodeSimple.append("DSC");
     m_DefectSubcodeSimple.append("DSZ");

     m_DefectSubcodeSimple.append("DNF");
     m_DefectSubcodeSimple.append("DNGV");
     m_DefectSubcodeSimple.append("DNZ");
     m_DefectSubcodeSimple.append("RFB");
     m_DefectSubcodeSimple.append("RFL");
     m_DefectSubcodeSimple.append("RFC");
     m_DefectSubcodeSimple.append("RFJ");
     m_DefectSubcodeSimple.append("RMB");
     m_DefectSubcodeSimple.append("RML");
     m_DefectSubcodeSimple.append("RMC");
     m_DefectSubcodeSimple.append("RMJ");
     m_DefectSubcodeSimple.append("RBB");
     m_DefectSubcodeSimple.append("RBL");
     m_DefectSubcodeSimple.append("RBC");
     m_DefectSubcodeSimple.append("RBJ");
     m_DefectSubcodeSimple.append("RTB");
     m_DefectSubcodeSimple.append("RTL");
     m_DefectSubcodeSimple.append("RTC");
     m_DefectSubcodeSimple.append("RTJ");
     m_DefectSubcodeSimple.append("IS");
     m_DefectSubcodeSimple.append("ISB");
     m_DefectSubcodeSimple.append("ISL");
     m_DefectSubcodeSimple.append("ISC");
     m_DefectSubcodeSimple.append("ISJ");
     m_DefectSubcodeSimple.append("IW");
     m_DefectSubcodeSimple.append("IWB");
     m_DefectSubcodeSimple.append("IWL");
     m_DefectSubcodeSimple.append("IWC");
     m_DefectSubcodeSimple.append("IWJ");
     m_DefectSubcodeSimple.append("ID");
     m_DefectSubcodeSimple.append("IDB");
     m_DefectSubcodeSimple.append("IDL");
     m_DefectSubcodeSimple.append("IDC");
     m_DefectSubcodeSimple.append("IDJ");
     m_DefectSubcodeSimple.append("IR");
     m_DefectSubcodeSimple.append("IRB");
     m_DefectSubcodeSimple.append("IRL");
     m_DefectSubcodeSimple.append("IRC");
     m_DefectSubcodeSimple.append("IRJ");
     m_DefectSubcodeSimple.append("IG");
     m_DefectSubcodeSimple.append("IGB");
     m_DefectSubcodeSimple.append("IGL");
     m_DefectSubcodeSimple.append("IGC");

     m_DefectSubcodeSimple.append("IGJ");
     m_DefectSubcodeSimple.append("OBB");
     m_DefectSubcodeSimple.append("OBC");
     m_DefectSubcodeSimple.append("OBI");
     m_DefectSubcodeSimple.append("OBJ");
     m_DefectSubcodeSimple.append("OBM");
     m_DefectSubcodeSimple.append("OBN");
     m_DefectSubcodeSimple.append("OBP");
     m_DefectSubcodeSimple.append("OBR");
     m_DefectSubcodeSimple.append("OBS");
     m_DefectSubcodeSimple.append("OBZ");
     m_DefectSubcodeSimple.append("VR");
     m_DefectSubcodeSimple.append("VC");
     m_DefectSubcodeSimple.append("VZ");
     m_DefectSubcodeSimple.append("GTP");
     m_DefectSubcodeSimple.append("GTPJ");
     m_DefectSubcodeSimple.append("GTPL");
     m_DefectSubcodeSimple.append("GTF");
     m_DefectSubcodeSimple.append("GTFJ");
     m_DefectSubcodeSimple.append("GTFL");
     m_DefectSubcodeSimple.append("GTU");
     m_DefectSubcodeSimple.append("GTUJ");
     m_DefectSubcodeSimple.append("GTUL");
     m_DefectSubcodeSimple.append("GRT");
     m_DefectSubcodeSimple.append("TB");
     m_DefectSubcodeSimple.append("TBI");
     m_DefectSubcodeSimple.append("TBD");
     m_DefectSubcodeSimple.append("TBC");
     m_DefectSubcodeSimple.append("TBA");
     m_DefectSubcodeSimple.append("TBB");
     m_DefectSubcodeSimple.append("TF");
     m_DefectSubcodeSimple.append("TFI");
     m_DefectSubcodeSimple.append("TFD");
     m_DefectSubcodeSimple.append("TFC");
     m_DefectSubcodeSimple.append("TFA");
     m_DefectSubcodeSimple.append("TFB");
     m_DefectSubcodeSimple.append("TR");
     m_DefectSubcodeSimple.append("TRI");
     m_DefectSubcodeSimple.append("TRD");
     m_DefectSubcodeSimple.append("TRC");
     m_DefectSubcodeSimple.append("TRA");
     m_DefectSubcodeSimple.append("TRB");
     m_DefectSubcodeSimple.append("TS");

     m_DefectSubcodeSimple.append("TSI");
     m_DefectSubcodeSimple.append("TSD");
     m_DefectSubcodeSimple.append("TSC");
     m_DefectSubcodeSimple.append("TSA");
     m_DefectSubcodeSimple.append("TSB");
     m_DefectSubcodeSimple.append("ISSR");
     m_DefectSubcodeSimple.append("ISSRB");
     m_DefectSubcodeSimple.append("ISSRH");
     m_DefectSubcodeSimple.append("ISSRL");
     m_DefectSubcodeSimple.append("ISGT");
     m_DefectSubcodeSimple.append("ISZ");
     m_DefectSubcodeSimple.append("LD");
     m_DefectSubcodeSimple.append("LL");
     m_DefectSubcodeSimple.append("LLD");
     m_DefectSubcodeSimple.append("LLU");
     m_DefectSubcodeSimple.append("LR");
     m_DefectSubcodeSimple.append("LRU");
     m_DefectSubcodeSimple.append("LRD");
     m_DefectSubcodeSimple.append("LU");
     m_DefectSubcodeSimple.append("ACB");
     m_DefectSubcodeSimple.append("ACO");
     m_DefectSubcodeSimple.append("ACOM");
     m_DefectSubcodeSimple.append("ACOP");
     m_DefectSubcodeSimple.append("ACOH");
     m_DefectSubcodeSimple.append("ADP");
     m_DefectSubcodeSimple.append("AEP");
     m_DefectSubcodeSimple.append("AJB");
     m_DefectSubcodeSimple.append("AM");
     m_DefectSubcodeSimple.append("AMH");
     m_DefectSubcodeSimple.append("AOC");
     m_DefectSubcodeSimple.append("ATC");
     m_DefectSubcodeSimple.append("AWA");
     m_DefectSubcodeSimple.append("AWW");
     m_DefectSubcodeSimple.append("AZ");
     m_DefectSubcodeSimple.append("MCU");
     m_DefectSubcodeSimple.append("MGO");
     m_DefectSubcodeSimple.append("MGP");
     m_DefectSubcodeSimple.append("MJL");
     m_DefectSubcodeSimple.append("MLC");
     m_DefectSubcodeSimple.append("MMC");
     m_DefectSubcodeSimple.append("MSC");
     m_DefectSubcodeSimple.append("MSA");
     m_DefectSubcodeSimple.append("MWL");
     m_DefectSubcodeSimple.append("MWLS");
     m_DefectSubcodeSimple.append("MWM");
     m_DefectSubcodeSimple.append("MY");
     m_DefectSubcodeSimple.append("MYV");
     m_DefectSubcodeSimple.append("MYN");

    //Structural Defect Coding
    m_DefectCodeSimple.append("C");
    m_DefectCodeSimple.append("F");
    m_DefectCodeSimple.append("B");
    m_DefectCodeSimple.append("H");
    m_DefectCodeSimple.append("D");
    m_DefectCodeSimple.append("X");
    m_DefectCodeSimple.append("J");
    m_DefectCodeSimple.append("S");
    m_DefectCodeSimple.append("K");
    m_DefectCodeSimple.append("LF");
    m_DefectCodeSimple.append("WF");
    m_DefectCodeSimple.append("RP");
    m_DefectCodeSimple.append("BRICKWORK");
    m_DefectCodeSimple.append("D");
    m_DefectCodeSimple.append("R");
    m_DefectCodeSimple.append("I");
    m_DefectCodeSimple.append("OB");
    m_DefectCodeSimple.append("V");
    m_DefectCodeSimple.append("G");
    m_DefectCodeSimple.append("T");
    m_DefectCodeSimple.append("IS");
    m_DefectCodeSimple.append("L");
    m_DefectCodeSimple.append("A");
    m_DefectCodeSimple.append("M");
    m_DefectCodeSimple.append("I");
    m_DefectCodeSimple.append("DN");
    m_DefectCodeSimple.append("P");


//    m_PosWidget = new PainterWidget(PainterType::PAINTER_TYPE_POSITION, this);
//    m_PosWidget->setGeometry(1300, 280, 134, 140);
//    m_PosWidget->raise();
//    m_PosWidget->setVisible(false);
//    ui->ClockBgLab_en->setVisible(false);
//    ui->ClockSwitchLab->setAttribute(Qt::WA_Hover, true);
//    ui->ClockSwitchLab->installEventFilter(this);
}

void BugItem::GetReportData()
{
    m_code = " ";
    m_fullcode = " ";
    m_descripe = " ";
    m_position = " ";
    m_code = ui->DefectcodeVal->text();
    m_fullcode = ui->SubcodeVal->text();
    m_descripe = ui->DefectcodeCBox->currentText() + " " + ui->DefectcodeVal->text() + ", " + m_BugInfo.modifier().c_str() + ",  " + m_BugInfo.continuous().c_str();
    m_position = "Position: "+ui->ClockVal1->text() + " " + "to" + " "  +ui->ClockVal2->text();
}

void BugItem::on_DefectgroupsCBox_currentIndexChanged(int index)
{
    ui->DefectcodeCBox->clear();
    ui->DefectcodeVal->clear();
    if(index < 0)
        return;
    int start, stop;
    if(ui->ManholeBtn->isChecked())
    {
        start = 24;
        stop = 26;
        for(int i = start; i <= stop; i++)
        {
            ui->DefectcodeCBox->addItem(m_DefectCode.at(i));
        }
        ui->DefectcodeCBox->setCurrentIndex(0);
        return;
    }

    if(index == 0)
    {
        start = 0;
        stop = 11;
    }
    else if(index == 1)
    {
        start = 12;
        stop = 17;
    }
    else if(index == 2)
    {
        start = 18;
        stop = 21;
    }
    else if(index == 3)
    {
        start = 22;
        stop = 22;
    }
    for(int i = start; i <= stop; i++)
    {
        ui->DefectcodeCBox->addItem(m_DefectCode.at(i));
    }
}

void BugItem::on_DefectcodeCBox_currentIndexChanged(int index)
{
    ui->SubcodeCBox->clear();
    ui->SubcodeVal->clear();
    if(index < 0)
        return;
    int start, stop;
    start = -1;
    stop = -1;
    int base = 0;
    if(ui->DefectgroupsCBox->currentIndex() == 0)
    {
        if(index == 0)
        {
             start = 0;
             stop = 4;
        }
        else if(index == 1)
        {
             start = 5;
             stop = 9;
        }
        else if(index == 2)
        {
             start = 10;
             stop = 11;
        }
        else if(index == 3)
        {
             start = 12;
             stop = 13;
        }
        else if(index == 4)
        {
             start = 14;
             stop = 20;
        }
        else if(index == 5)
        {
             start = 21;
             stop = 21;
        }
        else if(index == 6)
        {
             start = 22;
             stop = 33;
        }
        else if(index == 7)
        {
             start = 34;
             stop = 45;
        }
        else if(index == 8)
        {
             start = 46;
             stop = 58;
        }
        else if(index == 9)
        {
             start = 59;
             stop = 63;
        }
        else if(index == 10)
        {
             start = 64;
             stop = 71;
        }
        else if(index == 11)
        {
             start = 72;
             stop = 77;
        }
        base = index;
    }
    if(ui->DefectgroupsCBox->currentIndex() == 1)
    {
        if(index == 0)
        {
             start = 78;
             stop = 88;
        }
        else if(index == 1)
        {
             start = 89;
             stop = 104;
        }
        else if(index == 2)
        {
             start = 105;
             stop = 129;
        }
        else if(index == 3)
        {
             start = 130;
             stop = 139;
        }
        else if(index == 4)
        {
             start = 140;
             stop = 142;
        }
        else if(index == 5)
        {
             start = 143;
             stop = 152;
        }
        base= 12+index;
    }
    if(ui->DefectgroupsCBox->currentIndex() == 2)
    {
        if(index == 0)
        {
             start = 153;
             stop = 176;
        }
        else if(index == 1)
        {
             start = 177;
             stop = 182;
        }
        else if(index == 2)
        {
             start = 183;
             stop = 190;
        }
        else if(index == 3)
        {
             start = 191;
             stop = 205;
        }
        base = 18+index;
    }
    if(ui->DefectgroupsCBox->currentIndex() == 3)
    {
        if(index == 0)
        {
             start = 206;
             stop = 219;
        }
        base = 22;
    }
    ui->DefectcodeVal->setText(m_DefectCodeSimple.at(base));
    if(start < 0)
        return;
    for(int i = start; i <= stop; i++)
    {
        ui->SubcodeCBox->addItem(m_DefectSubcode.at(i));
    }
    ui->SubcodeCBox->setCurrentIndex(0);
}

void BugItem::on_SubcodeCBox_currentIndexChanged(const QString &arg1)
{
    int i = 0;
    if(arg1 == "Other")
    {
        if(ui->DefectcodeCBox->currentText() == "SURFACE DAMAGE")
             ui->SubcodeVal->setText("SZ");
        if(ui->DefectcodeCBox->currentText() == "LINING FEATURES")
             ui->SubcodeVal->setText("LFZ");
        if(ui->DefectcodeCBox->currentText() == "WELD FAILURE")
             ui->SubcodeVal->setText("WFZ");
        if(ui->DefectcodeCBox->currentText() == "POINT REPAIR")
             ui->SubcodeVal->setText("RPZ");
        if(ui->DefectcodeCBox->currentText() == "OBSTACLES/OBSTRUCTIONS")
             ui->SubcodeVal->setText("OBZ");
        if(ui->DefectcodeCBox->currentText() == "VERMIN")
             ui->SubcodeVal->setText("VZ");
        if(ui->DefectcodeCBox->currentText() == "INTRUDING SEALING MATERIAL")
             ui->SubcodeVal->setText("ISZ");
        if(ui->DefectcodeCBox->currentText() == "ACCESS POINT")
             ui->SubcodeVal->setText("AZ");

    }
    else
    {
        while(i < m_DefectSubcode.count())
        {

            if(arg1 == m_DefectSubcode.at(i))
            {
                if(ui->DefectcodeCBox->currentText() == "FRACTURE")
                    ui->SubcodeVal->setText(m_DefectSubcodeSimple.at(i+5));
                else if(ui->DefectcodeCBox->currentText() == "HOLE")
                    ui->SubcodeVal->setText(m_DefectSubcodeSimple.at(i+2));
                else if(ui->DefectcodeCBox->currentText() == "WELD FAILURE" && ui->DefectcodeVal->text() != "Other")
                    ui->SubcodeVal->setText(m_DefectSubcodeSimple.at(i+59));
                else
                    ui->SubcodeVal->setText(m_DefectSubcodeSimple.at(i));
                break;
            }
            i++;
        }
    }
}

void BugItem::SlotCheckChanged(bool arg)
{
    if(arg)
    {
        ui->HeadBox->setCheckState(Qt::CheckState::Checked);
        checkstate = true;
    }
    else
    {
        ui->HeadBox->setCheckState(Qt::CheckState::Unchecked);
         checkstate = false;
    }
}

void BugItem::SlotGetText()
{
    int time = 0;
    m_BugInfo.set_image_id(ui->FilenameVal_en->text().toStdString());
    m_BugInfo.set_image_path(ui->FilepathVal_en->text().toStdString());
    m_BugInfo.set_bug_standard(ui->StandardLab->text().toStdString());
    m_BugInfo.set_image_path(ui->FilepathVal_en->text().toStdString());
    m_BugInfo.set_pipenumber(ui->PipesegmentVal->text().toStdString());
    double num = ui->DistanceVal_en->text().toDouble();
    float formattedStr = QString::number(num, 'f', 2).toFloat();
    m_BugInfo.set_distance(formattedStr);
  //  m_BugInfo.set_distance(ui->DistanceVal_en->text().toFloat());
    QStringList timelist = ui->TimeVal_en->text().split(":");
    for(int i = 0; i < timelist.length(); i++)
    {
        time += timelist.at(i).toInt() * qPow(60, (2 - i));
    }
   m_BugInfo.set_time_in_video(time);

    if(ui->NodefectBtn->isChecked())
    {
       m_BugInfo.set_type(QString("None").toStdString());
    }
    else
    {
        if(ui->MainlineBtn->isChecked())
        {
            m_BugInfo.set_type(QString("Mainline").toStdString());
        }
        else if(ui->ManholeBtn->isChecked())
        {
           m_BugInfo.set_type(QString("Manhole").toStdString());
        }
        else if(ui->LateralBtn->isChecked())
        {
           m_BugInfo.set_type(QString("Lateral").toStdString());
        }
    }
    m_BugInfo.set_bug_groups(ui->DefectgroupsCBox->currentText().toStdString());
    m_BugInfo.set_bug_code(ui->DefectcodeCBox->currentText().toStdString());
    m_BugInfo.set_bug_codesimple(ui->DefectcodeVal->text().toStdString());
    m_BugInfo.set_sub_code(ui->SubcodeCBox->currentText().toStdString());
    m_BugInfo.set_sub_code_simple(ui->SubcodeVal->text().toStdString());
    m_BugInfo.set_clock_description((ui->ClockVal1->text().toInt() *100 + ui->ClockVal2->text()).toInt());
    float length = ui->DefectlengthVal_en->text().toFloat();
    QString formattedStr1 = QString::number(length, 'f', 2);
    float formattedNum1 = formattedStr1.toFloat();
    m_BugInfo.set_length(formattedNum1);
    m_BugInfo.set_clock(ui->TimeVal_en->text().toStdString());
   // m_BugInfo.set_length(ui->DefectlengthVal_en->text().toFloat());
    m_BugInfo.set_remark(ui->DefectremarkVal->toPlainText().toStdString());
    m_BugInfo.set_clock1(ui->ClockVal1->text().toInt());
    m_BugInfo.set_clock2(ui->ClockVal2->text().toInt());
    m_remark = ui->DefectremarkVal->toPlainText();
    emit SigSetBug(m_BugInfo);
}

void BugItem::SlotSetImg(QPixmap map)
{
   ui->label->setPixmap(map);
   ui->label->setScaledContents(true);
}

void BugItem::on_HeadBox_stateChanged(int arg1)
{
    if(arg1 == 0)
    {
        checkstate = false;
        emit SigSetCheck(false);
    }
    if(arg1 == 2)
    {
         checkstate = true;
         emit SigSetCheck(true);
    }
}

bool BugItem::GetCheckState()
{
    return  ui->HeadBox->isChecked();
}

QString BugItem::GetBugName()
{
    return m_currentpath;
}
