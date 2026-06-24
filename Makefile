PROJECT = iwan

CXXFLAGS += $(shell pkg-config --cflags gtkmm-4.0) $(shell pkg-config --cflags gtk4-layer-shell-0)
LDFLAGS += $(shell pkg-config --libs gtkmm-4.0) $(shell pkg-config --libs gtk4-layer-shell-0)

$(PROJECT): main.o
	$(CXX) $(LDFLAGS) $^ -o $@

clean:
	rm -rf $(PROJECT) *.o

.PHONY: clean
