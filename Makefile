COMMON_SRC = main.c input.c table_ui.c
LIB_SRC = table.c
HEADERS = $(wildcard *.h)

COMMON_OBJ = $(COMMON_SRC:.c=.o)
LIB_OBJ = $(LIB_SRC:.c=.o)

TARGET = lab3_b
LIB = libtable.a

all: $(TARGET)

$(TARGET): $(COMMON_OBJ) $(LIB)
	gcc -o $@ $(COMMON_OBJ) -L. -ltable -lreadline

$(LIB): $(LIB_OBJ)
	ar rcs $@ $^

%.o: %.c $(HEADERS)
	gcc -c $< -o $@

clean:
	rm -f $(TARGET) $(LIB) $(COMMON_OBJ) $(LIB_OBJ)
