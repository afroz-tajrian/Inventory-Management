#ifndef STARTUP_H
#define STARTUP_H

#include <QWidget>

class Startup : public QWidget
{
    Q_OBJECT
public:
    explicit Startup(QWidget *parent = nullptr);

signals:
    void openLogin();
    void openRegister();
};

#endif // STARTUP_H
