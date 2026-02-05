#ifndef FORMVIEWWND_H
#define FORMVIEWWND_H

#include <QFrame>
#include <QMouseEvent>
#include "ui_FormViewWnd.h"

class FormViewWnd : public QFrame
{
    Q_OBJECT

public:
    FormViewWnd(short wndID, QWidget *parent = 0);
    ~FormViewWnd();

    short getWndID();
    void selectWnd(bool selectFlag);
    int getPlayerID();

    void StretchPlay(bool stretchFlag);
    void Snapshot(const char* snapshotType, char* robotID, short channelID);
private:
    void mouseReleaseEvent(QMouseEvent* event);
    void mouseDoubleClickEvent(QMouseEvent* event);
    void resizeEvent(QResizeEvent* event);

signals:
    void signalSelect(short wndID);
    void signalDClicked(short wndID);

private:
    Ui::FormViewWnd ui;
    short			m_nWndID;
    int             m_nPlayerID;
};

#endif // FORMVIEWWND_H
