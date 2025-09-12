#include "../includes/CalculatorWindow.h"

CalculatorWindow::CalculatorWindow() {
    set_title("Calculatrice Moderne");
    set_default_size(300, 400);
    
    entry.set_editable(false);
    entry.set_margin(10);
    entry.set_alignment(Gtk::Align::FILL);
    entry.set_text("0");
    
    vbox.append(entry);
    vbox.append(grid);
    set_child(vbox);
    
    // Liste des boutons avec le point décimal ajouté
    std::vector<std::vector<std::string>> buttons = {
        {"7", "8", "9", "/"},
        {"4", "5", "6", "*"},
        {"1", "2", "3", "-"},
        {"0", ".", "(", ")"},
        {"C", "DEL", "=", "+"}
    };
    
    int row = 0;
    for (auto& line : buttons) {
        int col = 0;
        for (auto& label : line) {
            if (label.empty()) { 
                col++; 
                continue; 
            }
            
            auto btn = Gtk::make_managed<Gtk::Button>(label);
            
            // Ajouter les classes CSS selon le type
            auto styleContext = btn->get_style_context();
            if (isdigit(label[0])) {
                styleContext->add_class("digit");
            }
            else if (label == "+" || label == "-" || label == "*" || label == "/") {
                styleContext->add_class("operator");
            }
            else if (label == "(" || label == ")") {
                styleContext->add_class("parenthesis");
            }
            else if (label == "C" || label == "=") {
                styleContext->add_class("special");
            }
            else if (label == "DEL") {
                styleContext->add_class("delete");
            }
            else if (label == ".") {
                styleContext->add_class("decimal"); // Nouvelle classe pour le point décimal
            }
            
            btn->set_expand(true);
            btn->set_margin(5);
            btn->signal_clicked().connect(
                sigc::bind(sigc::mem_fun(*this, &CalculatorWindow::onButtonClicked), label)
            );
            
            grid.attach(*btn, col, row, 1, 1);
            col++;
        }
        row++;
    }
    
    // Charger le CSS
    auto cssProvider = Gtk::CssProvider::create();
    cssProvider->load_from_path("styles/style.css");
    Gtk::StyleContext::add_provider_for_display(
        Gdk::Display::get_default(), 
        cssProvider, 
        GTK_STYLE_PROVIDER_PRIORITY_USER
    );
}

void CalculatorWindow::onButtonClicked(const Glib::ustring& label) {
    Glib::ustring currentText = entry.get_text();
    
    if (label == "C") {
        entry.set_text("0");
        resultDisplayed = false;
    }
    else if (label == "DEL") {
        if (!currentText.empty()) {
            if (currentText.length() == 1 || currentText == "Erreur") {
                entry.set_text("0");
            } else {
                currentText = currentText.substr(0, currentText.size() - 1);
                entry.set_text(currentText);
            }
        }
        resultDisplayed = false;
    }
    else if (label == "=") {
        std::string result = logic.evaluate(currentText);
        entry.set_text(result);
        resultDisplayed = true;
    }
    else if (label == ".") {
        // Gestion spéciale pour le point décimal
        if (resultDisplayed) {
            entry.set_text("0.");
            resultDisplayed = false;
        }
        else {
            // Vérifier si le nombre actuel contient déjà un point
            std::string text = currentText;
            bool hasDecimalInCurrentNumber = false;
            
            // Trouver le début du nombre actuel (après le dernier opérateur)
            size_t lastOpPos = std::string::npos;
            for (int i = text.length() - 1; i >= 0; i--) {
                if (text[i] == '+' || text[i] == '-' || text[i] == '*' || 
                    text[i] == '/' || text[i] == '(' || text[i] == ')') {
                    lastOpPos = i;
                    break;
                }
            }
            
            std::string currentNumber;
            if (lastOpPos != std::string::npos) {
                currentNumber = text.substr(lastOpPos + 1);
            } else {
                currentNumber = text;
            }
            
            // Ajouter le point seulement si le nombre actuel n'en a pas déjà un
            if (currentNumber.find('.') == std::string::npos) {
                if (currentText == "0") {
                    entry.set_text("0.");
                } else if (currentNumber.empty()) {
                    // Si on est après un opérateur, ajouter "0."
                    entry.set_text(currentText + "0.");
                } else {
                    entry.set_text(currentText + ".");
                }
            }
        }
    }
    else {
        // Gestion des autres boutons (chiffres, opérateurs, parenthèses)
        if (resultDisplayed && (isdigit(label[0]) || label == ".")) {
            entry.set_text(label);
            resultDisplayed = false;
        } 
        else {
            // Gestion spéciale pour remplacer "0" initial
            if (currentText == "0" && isdigit(label[0])) {
                entry.set_text(label);
            }
            else {
                entry.set_text(currentText + label);
            }
            resultDisplayed = false;
        }
    }
}