import processing.serial.*;
Serial myPort;
float angle = 0, distance = 0;
String data = "";
float maxDistance = 50; 
int blinkCounter = 0; 
boolean serialConnected = false;

void setup() {
  size(800, 600); 
  
  println("Available Serial Ports:");
  printArray(Serial.list());
  
  
  try {
    myPort = new Serial(this, Serial.list()[0], 9600); 
    myPort.bufferUntil('\n');
    serialConnected = true;
    println("Connected to: " + Serial.list()[0]);
  } catch (Exception e) {
    println("Error connecting to serial port: " + e.getMessage());
    serialConnected = false;
  }
  
  background(0); 
  textAlign(LEFT, TOP); 
}

void draw() {
 
  fill(0, 20);
  rect(0, 0, width, height);
  
 
  if (!serialConnected) {
    fill(255, 0, 0);
    textSize(24);
    text("No Serial Connection!", 20, 30);
    return;
  }
  
 
  stroke(0, 255, 0); 
  noFill();
  ellipse(width/2, height, 400, 400); 
  ellipse(width/2, height, 300, 300); 
  ellipse(width/2, height, 200, 200); 
  ellipse(width/2, height, 100, 100); 
  

  fill(0, 255, 0);
  textSize(12);
  text("50 cm", width/2 + 210, height - 200);
  text("37.5 cm", width/2 + 160, height - 150);
  text("25 cm", width/2 + 110, height - 100);
  text("12.5 cm", width/2 + 60, height - 50);
  
 
  float rad = radians(angle);
  float r = map(distance, 0, maxDistance, 0, 200); 
  float x = r * cos(rad);
  float y = r * sin(rad);
  line(width/2, height, width/2 + x, height - y);
  
  
  if (distance < 20 && distance > 0) {
    if (blinkCounter % 10 < 5) {
      fill(255, 0, 0); 
    } else {
      fill(255, 100, 100); 
    }
    blinkCounter++;
    fill(255, 0, 0);
    textSize(24);
    text("Object Detected!", width - 200, 30);
  } else {
    fill(0, 255, 0); 
    blinkCounter = 0;
  }
  ellipse(width/2 + x, height - y, 12, 12);
  
  fill(255);
  textSize(20);
  text("Distance: " + nf(distance, 0, 1) + " cm", 20, 30);
  text("Angle: " + int(angle) + "°", 20, 60);
}

void serialEvent(Serial myPort) {
  try {
    data = myPort.readStringUntil('\n');
    if (data != null) {
      data = trim(data);
      println("Received: " + data);
      String[] values = split(data, ",");
      if (values.length == 2) {
        angle = float(values[0]);
        distance = float(values[1]);
      }
    }
  } catch (Exception e) {
    println("Error reading serial data: " + e.getMessage());
  }
}