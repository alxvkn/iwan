#include <filesystem>
#include <iostream>
#include "gtkmm/eventcontroller.h"

#include <gtkmm.h>

#include <gtk4-layer-shell.h>

class SearchBox : public Gtk::Window {
    public:
        SearchBox() {
            set_gtk_layer();
            setup_key_handler();

            set_title("iwan");
            set_default_size(800, 100);

            set_child(box);

            search_entry.set_hexpand(true);

            box.append(search_entry);

            button.set_label("iwan");
            button.signal_clicked().connect(sigc::mem_fun(*this, &SearchBox::button_handler));

            box.append(button);
        }
    private:
        Gtk::Box box;
        Gtk::SearchEntry search_entry;
        Gtk::Button button;

        void setup_key_handler() {
            auto key_controller = Gtk::EventControllerKey::create();
            key_controller->set_propagation_phase(Gtk::PropagationPhase::CAPTURE);
            key_controller->signal_key_pressed().connect(sigc::mem_fun(*this, &SearchBox::key_handler), false);

            add_controller(key_controller);
        }

        bool key_handler(guint keyval, guint keycode, Gdk::ModifierType state) {
            if (keyval == GDK_KEY_Escape) {
                close();
                return false;
            }
            return false;
        }

        void set_gtk_layer() {
            gtk_layer_init_for_window(gobj());
            gtk_layer_set_layer(gobj(), GTK_LAYER_SHELL_LAYER_OVERLAY);
            gtk_layer_set_keyboard_mode(gobj(), GTK_LAYER_SHELL_KEYBOARD_MODE_EXCLUSIVE);
        }

        void button_handler() {
            close();
        }
};

const auto DOCUMENTS_PATH = std::filesystem::path(std::string(std::getenv("HOME")) + "/Documents");

int main(int argc, char** argv) {
    try {
        for (const auto& entry : std::filesystem::directory_iterator(DOCUMENTS_PATH)) {
            std::cout << entry.path().filename() << "\n";
        }
    } catch (const std::filesystem::filesystem_error& e) {
        std::cerr << e.what() << std::endl;
        return -1;
    }

    auto app = Gtk::Application::create("");

    return app->make_window_and_run<SearchBox>(argc, argv);
}
