#include <iostream>
#include <filesystem>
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

const int LegLs = 0; // Leg pin
const int FootL = 1; // Foot pin
const int TorsoL = 2; // Torso pin
const int LegRs = 3; // Leg pin
const int FootR = 4; // Foot pin
const int TorsoR = 5; // Torso pin

// !! Some lines need to be changed, some contain data intended for testing purposes !!
//TODO: Implement Position logic? (STANCE, LEFT, RIGHT, TRANSITION) 
//      Implement Left/Right Calibration?

int Pin_Assignment(std::string filename) {
  int pin;
  if (filename.find(".csv") == std::string::npos) {
                  filename += ".csv"; // Append .csv if not present
              }
  filename.erase(std::remove(filename.begin(), filename.end(), ' '), filename.end()); // Remove spaces from the filename
  filename[0] = toupper(filename[0]); // Capitalize the first letter of the filename

  if (filename == "LegsL.csv") {
      pin = LegLs;
  } else if (filename == "LegsR.csv") {
      pin = LegRs;
  } else if (filename == "FootL.csv") {
      pin = FootL;
  } else if (filename == "FootR.csv") {
      pin = FootR;
  } else if (filename == "HipsL.csv") {
      pin = TorsoL;
  } else if (filename == "HipsR.csv") {
      pin = TorsoR;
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
    // catalog = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 40}; // Initialize catalog with zeros
    return catalog;
  }
 
void New_Archive(std::string filename, std::vector<float> catalog){
            
            std::filesystem::path folder = std::filesystem::path(".") / "Calibration_Data";
            std::filesystem::create_directories(folder);
            std::filesystem::path filePath = folder / filename;
          
            std::ofstream file(filePath, std::ios::app); // Open the file in append mode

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
    std::string text2;

    // std::cout << "Indicate which sensor is being calibrated and press ENTER to continue... ( Legs, Foot, Hips )" << std::endl;
    // std::getline(std::cin, text); // Wait for user to press ENTER
    std::cout << "Enter name of patient and press ENTER, this will begin calibration." << std::endl;
    std::getline(std::cin, text2); 
    std::cout << "Beginning Calibration..." << std::endl;

    

    
    
    text2.erase(std::remove(text2.begin(), text2.end(), ' '), text2.end()); 
    text2[0] = toupper(text2[0]); 

    std::string text;

    for (int i = 0; i <= 5; i++) {
        if (i == 0){
           text = "LegsL";
        }
        else if (i == 1){
          text = "FootL";
        }
        else if (i == 2){
          text = "HipsL";
        }
        else if (i == 3){
          text = "LegsR";
        }
        else if (i == 4){
          text = "FootR";
        }
        else if (i == 5){
          text = "HipsR";
        }
        else {
          std::cout << "Calibration complete." << std::endl;
          break;
        }

        int pin = Pin_Assignment(text); // Assign pin based on user input
        std::vector<float> catalog = Calibration_Record(pin); // Calibrate the FSR Readings

        text.erase(std::remove(text.begin(), text.end(), ' '), text.end()); // Remove spaces from the filename
        text[0] = toupper(text[0]); // Capitalize the first letter of the filename
        if (text.find(".csv") == std::string::npos) {
                  text += "_" + text2 + ".csv"; // Append patient name and .csv if not present
              }
        
        New_Archive(text, catalog);
        std::cout << "Calibration complete. Data saved to: " << text << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(50)); // Wait for 50 milliseconds
    }
    
}
int main()
{
    loop();
    return 0;
}