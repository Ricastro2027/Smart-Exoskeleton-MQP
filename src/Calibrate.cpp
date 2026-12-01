#include <iostream>

#ifdef ARDUINO
#include <Arduino.h>
#else
extern int analogRead(int pin){
  return rand() % 1024; // Simulate analogRead for non-Arduino environments
} // Declare analogRead for non-Arduino environments
#include <chrono>
#include <thread>
#endif

using namespace std;
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

const int Legs = 0; // Leg pin
const int Foot = 1; // Foot pin
const int Torso = 2; // Torso pin

// !! Some lines need to be changed, some contain data intended for testing purposes !!

// Calibration #############################

int Pin_Assignment(std::string filename) {
  int pin;
  if (filename.find(".csv") == std::string::npos) {
                  filename += ".csv"; // Append .csv if not present
              }
  filename.erase(std::remove(filename.begin(), filename.end(), ' '), filename.end()); // Remove spaces from the filename
  filename[0] = toupper(filename[0]); // Capitalize the first letter of the filename

  if (filename == "Legs.csv") {
      pin = Legs;
  } else if (filename == "Foot.csv") {
      pin = Foot;
  } else if (filename == "Torso.csv") {
      pin = Torso;
  } else {
      std::cerr << "Invalid filename: " << filename << std::endl;
      return -1; // Return an error code
  }
  return pin;
}


std::vector<float> Calibration_Record(int pin) { // Calibrate the FSR Readings 
    // LEG_PIN = A0; //define the FSR pin

    std::vector<float> catalog;

    for (int i = 0; i < 100; i++) {
      std::this_thread::sleep_for(std::chrono::milliseconds(30)); // Wait for 30 milliseconds, 3s Calibration time per sensor
      float reading = analogRead(int(pin)); //read the FSR sensor value
      catalog.push_back(reading); // Add reading to the catalog
    }
    
    // Testing catalog
    catalog = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 40}; // Initialize catalog with zeros
    return catalog;
  }

void New_Archive(std::string filename, std::vector<float> catalog){
            
            std::string folder = "C:\\Users\\andre\\Downloads\\MQP Project\\Smart-Exoskeleton-MQP\\src\\Calibration_Data"; // Specify the folder path

            
            filename = folder + "\\" + filename; // Combine folder path and filename
            // Pulling data from selected pin
            std::ofstream file(filename, std::ios::app); // Open the file in append mode
            if (!file) {
                std::cerr << "Error opening file: " << filename << std::endl;

                file.open((filename), std::ios::out); // Create the file if it doesn't exist
            }
            
            for (size_t i = 0; i < catalog.size(); ++i) {
                file << catalog[i] << std::endl; // Write each reading to the file
            }

}

// ########################################################################
void loop(){
    std::cout << "Calibration in progress..." << std::endl;
    std::string text;
    std::string text2;

    std::cout << "Indicate which sensor is being calibrated and press ENTER to start... ( Legs, Foot, Torso )";
    std::getline(std::cin, text); // Wait for user to press ENTER
    std::cout << "Enter name of patient and press ENTER, this will begin calibration." << std::endl;
    std::getline(std::cin, text2); // Wait for user to press ENTER
    std::cout << "Beginning Calibration..." << std::endl;

    int pin = Pin_Assignment(text); // Assign pin based on user input
    std::vector<float> catalog = Calibration_Record(pin); // Calibrate the FSR Readings

    text.erase(std::remove(text.begin(), text.end(), ' '), text.end()); // Remove spaces from the filename
    text[0] = toupper(text[0]); // Capitalize the first letter of the filename
    
    text2.erase(std::remove(text2.begin(), text2.end(), ' '), text2.end()); 
    text2[0] = toupper(text2[0]); 

    if (text.find(".csv") == std::string::npos) {
                  text += "_" + text2 + ".csv"; // Append patient name and .csv if not present
              }


    New_Archive(text, catalog);
    std::cout << "Calibration complete. Data saved to: " << text << std::endl;

}
int main()
{
    loop();
    return 0;
}