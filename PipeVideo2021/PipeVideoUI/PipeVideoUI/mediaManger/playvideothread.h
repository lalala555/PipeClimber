#ifndef PLAYVIDEOTHREAD_H
#define PLAYVIDEOTHREAD_H

#include <QObject>

class PlayVideoThread: public QObject
{
    Q_OBJECT
public:
    PlayVideoThread();
public slots:
    void StartPlay();
};

#endif // PLAYVIDEOTHREAD_H
