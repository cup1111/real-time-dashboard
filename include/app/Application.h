#pragma once

#include <QApplication>

namespace App {

/**
 * Application class for dependency injection and initialization.
 * Manages application-wide resources and configuration.
 */
class Application {
public:
    explicit Application(int& argc, char** argv);
    ~Application();

    /**
     * Run the application main loop.
     * @return Exit code
     */
    int exec();

private:
    void setupApplication();

    QApplication app_;
};

} // namespace App

