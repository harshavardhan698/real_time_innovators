CC      = qcc
CFLAGS  = -Vgcc_ntoaarch64le -g -Wall -IINCLUDE
LDFLAGS = -Vgcc_ntoaarch64le -lpthread -lm

TARGET = VDS

OBJS = \
	src/sdv.o \
	src/motor.o \
	src/gpio.o \
	src/ultrasonic.o \
	src/led.o \
	src/buzzer.o \
	src/encoder.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) -o $(TARGET) $(OBJS)

src/sdv.o: src/sdv.c
	$(CC) $(CFLAGS) -c src/sdv.c -o src/sdv.o

src/motor.o: src/motor.c
	$(CC) $(CFLAGS) -c src/motor.c -o src/motor.o

src/gpio.o: src/gpio.c
	$(CC) $(CFLAGS) -c src/gpio.c -o src/gpio.o

src/ultrasonic.o: src/ultrasonic.c
	$(CC) $(CFLAGS) -c src/ultrasonic.c -o src/ultrasonic.o

src/led.o: src/led.c
	$(CC) $(CFLAGS) -c src/led.c -o src/led.o

src/buzzer.o: src/buzzer.c
	$(CC) $(CFLAGS) -c src/buzzer.c -o src/buzzer.o

src/encoder.o: src/encoder.c
	$(CC) $(CFLAGS) -c src/encoder.c -o src/encoder.o

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
