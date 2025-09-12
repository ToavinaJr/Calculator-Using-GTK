#include "../includes/CalculatorWindow.h"

int main(int argc, char *argv[]) {
    auto app = Gtk::Application::create("org.example.calculator");
    return app->make_window_and_run<CalculatorWindow>(argc, argv);
}
