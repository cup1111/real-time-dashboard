#include "app/Application.h"
#include "ui/MainWindow.h"
#include <QApplication>

using namespace App;

Application::Application(int& argc, char** argv)
    : app_(argc, argv)
{
    setupApplication();
}

Application::~Application() = default;

void Application::setupApplication() {
    // Set application metadata
    QApplication::setApplicationName("Realtime Dashboard");
    QApplication::setApplicationVersion("1.0.0");
    QApplication::setOrganizationName("RealTimeDash");

    // Set application style
    QApplication::setStyle("Fusion");
}

int Application::exec() {
    // Create and show main window
    UI::MainWindow mainWindow;
    mainWindow.show();

    return app_.exec();
}

