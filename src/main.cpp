// #include "PinConfig.h"
// #include "SystemState.h"
// #include "SafetyManager.h"

// #include <potentiometer_data.cpp>

#include <iostream>
#include <filesystem>

#ifdef ARDUINO // If using an Arduino, <Arduino.h> is included to provide access to Arduino functions and constants.
#include <Arduino.h>
#else
extern int analogRead(int pin){
  return rand() % 1024; // Simulate analogRead for non-Arduino environments
} 
#include <chrono>
#include <thread>
#endif

using namespace std;
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

// Sensor-only bench monitor. This firmware does NOT control motor drivers.
// E-stop is not wired/configured yet; a separate hardware safety circuit is mandatory.
// SafetyManager safety;
// ExoState state = ExoState::BOOT;
// Potentiometer pot;

//### Pin Assignments ###########################

const int FSR1_PIN = 0; // Left foot FSR
const int FSR2_PIN = 1; // Right foot FSR

//###############################################

//### Setup / Loop ##########################################
// void setup() {
//   Serial.begin(115200);
//   pinMode(Pins::ENABLE_BUTTON, INPUT_PULLUP);
//   analogReadResolution(12);
//   safety.begin();
//   state = ExoState::WAIT_FOR_START;

// }

// void loop() {
//   // A fault, once latched, prevents progression. No motor outputs exist.
//   if (safety.faulted()) state = ExoState::FAULT;
//   static uint32_t lastPrint = 0;
//   if (millis() - lastPrint >= 100) {
//     lastPrint = millis();
//     Serial.print("state=");
//     Serial.print(stateName(state));
//     Serial.print(", motor_permission=");
//     Serial.print(safety.motorPermission() ? 1 : 0);
//     Serial.print(", hipL_raw=");
//     Serial.print(analogRead(Pins::POT_HIP_LEFT));
//     Serial.print(", kneeL_raw=");
//     Serial.print(analogRead(Pins::POT_KNEE_LEFT));
//     Serial.print(", hipR_raw=");
//     Serial.print(analogRead(Pins::POT_HIP_RIGHT));
//     Serial.print(", kneeR_raw=");
//     Serial.print(analogRead(Pins::POT_KNEE_RIGHT));
//     Serial.print(", start_pressed=");
//     Serial.println(digitalRead(Pins::ENABLE_BUTTON) == LOW ? 1 : 0);
//     Serial.print(", pot_raw=");
//     Serial.print(pot.rawValue);
//     Serial.print(", pot_voltage=");
//     Serial.print(pot.voltage, 3);
//     Serial.print("V pot_angle=");
//     Serial.print(pot.angle, 1);
//     Serial.println(" deg");
//   }
// }
//#######################################################




// void Set_Phase(){
//     FSR1 = analogRead(FSR1_PIN); //read the FSR sensor value
//     FSR2 = analogRead(FSR2_PIN); //read the FSR sensor value
//     FSR_Threshold = 100; //set the threshold for FSR readings

//     if(csv.read("Calibration_Leg.csv")== null){ // IF no calibration data exists, calibrate the FSR readings
//         Calculate_Leg_Range(); // Calibrate the FSR Readings

//     } elseif(FSR1 > FSR_Threshold && FSR2 > FSR_Threshold) {
//         state = ExoState::STANCE; // Both FSRs are pressed, set state to STANCE

//     } elseif(FSR1 < FSR_Threshold && FSR2 > FSR_Threshold) {
//         state = ExoState::LEFT; // Left FSR is pressed, set state to LEFT

//     } elseif(FSR1 > FSR_Threshold && FSR2 < FSR_Threshold) {
//         state = ExoState::RIGHT; // Right FSR is pressed, set state to RIGHT

//     } else {
//         state = ExoState::TRANSITION; // One FSR is pressed and the other is not, set state to TRANSITION
//     }
// }


// void Motor_Effort_Adjust(std::string filename) {

//     std::ifstream file(filename);
//     if (!file.is_open()) {
//         std::cerr << "Error opening file: " << filename << std::endl;
//         return;
//     }
//     std::string line;
//     for (int i = file.size(); i > 0; --i) {
//         std::getline(file, line); // Read the last line of the file
//     }
//     std::getline(file, line); // Read the first line (header)

//     archive = csv.read("Calibration_Data\\Calibration_Leg.csv"); //read the calibration data from the CSV file
//     new_reading = analogRead(LEG_PIN); //read the FSR sensor value
    
//     Adjustment = (new_reading - archive.min) / archive.range; // calculate the adjustment factor based on the new reading and the calibration data

//     if (state == ExoState::STANCE){
//         Motor_Effort = Motor_Effort + Adjustment; // Increase motor output
//         return Motor_Effort;
//     }
    
// }
// /

// void Calculate_Leg_Range() { % Calibrate the FSR Readings 
//     catalog = Calibration_Record(LEG_PIN); %call the Calibration_Record function to get the readings

//     if len(catalog) <= 99 {
//         println("Calibration failed/incomplete.");
//         return 0; % return 0 if there are no readings
//     } else {
//         min = min(catalog); %find the minimum reading
//         max = max(catalog); %find the maximum reading
//         range = (max - min); %calculate the range of analog readings
//         New_Archive("Calibration_Leg.csv", catalog, range, min, max); %archive the calibration data
//         return range;
//     }
// }
// void RainbowGenerator(bool clockwise, int step){
//     if (clockwise){ // Clockwise
//         if (step = 1){ return [1,1,0,0]}
//         if (step = 2){ return [0,1,1,0]}
//         if (step = 3){ return [0,0,1,1]}
//         if (step = 4){ return [1,0,0,1]}
//     } 
//     if (!clockwise){ // Counter-Clockwise
//         if (step = 1){ return [1,0,0,1]}
//         if (step = 2){ return [1,1,0,0]}
//         if (step = 3){ return [0,1,1,0]}
//         if (step = 4){ return [0,0,1,1]}
//     }
    
// }
// void MotorRotation(target){
//         APOS = A1 // A+
//         ANEG = A2 // A-
//         BPOS = A3 // B+
//         BNEG = A4 // B-

//     if Motor_Effort_Adjust < 0{ // If Clockwise
//         for (i = 1; i <=5; i++){
//             [A, B, C, D] = RainbowGenerator(True, i)
//             analogWrite(A1, (A*Motor_Effort_Adjust))
//             analogWrite(A2, (B*Motor_Effort_Adjust))
//             analogWrite(A3, (C*Motor_Effort_Adjust))
//             analogWrite(A4, (D*Motor_Effort_Adjust))
//             if (i = 4){i = 0}
//             if (Motor_Effort_Adjust <=0.03){ // Stop if under 3%
//                 return}
//         }
//     }
//     if Motor_Effort_Adjust >= 0{ // If Counter-Clockwise
//         for (i = 1; i <=5; i++){
//             [A, B, C, D] = RainbowGenerator(False, i)
//             analogWrite(A1, (A*Motor_Effort_Adjust))
//             analogWrite(A2, (B*Motor_Effort_Adjust))
//             analogWrite(A3, (C*Motor_Effort_Adjust))
//             analogWrite(A4, (D*Motor_Effort_Adjust))
//             if (i = 4){i = 0}
//             if (Motor_Effort_Adjust <=0.03){ // Stop if under 3%
//                 return}
//         }
//     }
// }
void Pull_Archive_Data(std::string filename, std::filesystem::path folder) {


// Multiple file lookup
    std::filesystem::path filePath = folder / filename;
    std::ifstream file(filePath);
    if (!file.is_open()) {
        std::cerr << "Error opening file in Pull_Archive_Data: " << filePath << std::endl;
        
    } 
// Pull Data
    std::vector<float> catalog;
    std::string line;
    while (std::getline(file, line)) {
        try {
            float reading = std::stof(line);
            catalog.push_back(reading);
        } catch (const std::invalid_argument& e) {
            std::cerr << "Invalid data in file: " << line << std::endl;
        }
    }
    file.close();

    if (catalog.empty()) {
        std::cerr << "No valid data found in file: " << filePath << std::endl;
        
    }

    float min = *std::min_element(catalog.begin(), catalog.end());
    float max = *std::max_element(catalog.begin(), catalog.end());
    float range = max - min;

    std::cout << "Calibration Data for " << filename << ": Min=" << min << ", Max=" << max << ", Range=" << range << std::endl;

}


void Chart_Lookup(std::string patient_name){
    
    namespace fs = std::filesystem;
    fs::path folder = fs::path(".") / "Calibration_Data";
    for (const auto& entry : fs::directory_iterator(folder)) {
        if (entry.is_regular_file() && entry.path().filename().string().find(patient_name) != std::string::npos) {
            std::cout << "Found calibration file for patient: " << entry.path().filename() << std::endl;
            Pull_Archive_Data(entry.path().filename().string(), folder); // Call Pull_Archive_Data with the full path of the file
            
        }
        
    }
}
void loop(){
    Chart_Lookup("Test"); // Replace "Patient_Name" with the actual patient name
    
}
int main() {
    std::string eBreak;
    // setup();
    std::cout << "Enter the name of patient/user" << std::endl;
    std::string patient_name;
    std::getline(std::cin, patient_name); // Wait for user to press ENTER
    std::cout << "Setting up " << patient_name << "'s exoskeleton..." << std::endl;
    patient_name.erase(std::remove(patient_name.begin(), patient_name.end(), ' '), patient_name.end()); // Remove spaces from the filename
    patient_name[0] = toupper(patient_name[0]); // Capitalize the first letter of the filename
    
    while (true) {
        loop();
        std::cout << "Assisting patient's mobility... Press ENTER to exit." << std::endl;
        std::getline(std::cin, eBreak); // Wait for user to press ENTER
        if (eBreak.empty()) {
            std::cout << "Exiting..." << std::endl;
            return 0; // Exit the loop if user presses ENTER
        }
    }
}

