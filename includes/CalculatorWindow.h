#ifndef CALCULATORWINDOW_H
#define CALCULATORWINDOW_H

#include <gtkmm.h>
#include "CalculatorLogic.h"

class CalculatorWindow : public Gtk::Window {
public:
    CalculatorWindow();

private:
    void onButtonClicked(const Glib::ustring& label);

    Gtk::Box vbox{Gtk::Orientation::VERTICAL};
    Gtk::Entry entry;
    Gtk::Grid grid;
    bool resultDisplayed = false; 
    CalculatorLogic logic;
};

#endif
