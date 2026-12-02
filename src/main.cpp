// #include "PinConfig.h"
// #include "SystemState.h"
// #include "SafetyManager.h"


#include <iostream>
#include <filesystem>

#ifdef ARDUINO // If using an Arduino, <Arduino.h> is included to provide access to Arduino functions and constants.
#include <Arduino.h>
#include <potentiometer_data.cpp>
Potentiometer pot; // Create an instance of the Potentiometer class

#else
extern int analogRead(int pin){
  return rand() % 1024; // Simulate analogRead for non-Arduino environments
} 
//extern Potentiometer pot;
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
const int LEG_PINR = 2; // Leg FSR
const int LEG_PINL = 3; // Leg FSR
const int HIP_PINR = 4; // Hip FSR
const int HIP_PINL = 5; // Hip FSR

//###############################################
//### ExoStates ######################################
struct ExoState {
    enum State {
        WAIT_FOR_START,
        STANCE,
        LEFT,
        RIGHT,
        TRANSITION,
        BREAK
    };
};
//############################################
//### Structs ######################################
struct CalibrationData {
    std::string name;
    float min;
    float max;
    float range;
};

struct PatientCalibration {
    std::string patientName;
    CalibrationData footData;
    CalibrationData legData;
    CalibrationData hipData;
};
struct MotorAdjustment {
    float legAdjustmentL;
    float legAdjustmentR;
    float hipAdjustmentL;
    float hipAdjustmentR;
};
//##########################################################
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




ExoState::State Set_Phase(){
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
    return ExoState::STANCE; // Placeholder return value, replace with actual logic
}


MotorAdjustment Motor_Effort_Adjust(PatientCalibration patient) { // Try creating all adjustments

    std::string LegFile = "Calibration_Data\\Legs_" + patient.patientName + ".csv";
    std::string HipFile = "Calibration_Data\\Hips_" + patient.patientName + ".csv";

    std::ifstream file(LegFile);
    if (!file.is_open()) {
        std::cerr << "Error opening file: " << LegFile << std::endl;
        return MotorAdjustment{0.0f, 0.0f, 0.0f, 0.0f};
    }
    // std::string line;
    // for (int i = file.size(); i > 0; --i) {
    //     std::getline(file, line); // Read the last line of the file
    // }
    // std::getline(file, line); // Read the first line (header)

    float leg_readingL = analogRead(LEG_PINL); //read the FSR sensor value
    float leg_readingR = analogRead(LEG_PINR); //read the FSR sensor value
    float hip_readingL = analogRead(HIP_PINL); //read the FSR sensor value
    float hip_readingR = analogRead(HIP_PINR); //read the FSR sensor value

    // Update with Left/Right data from calibration 
    float AdjustmentLegL = ((leg_readingL - patient.legData.range) / patient.legData.range); // calculate the adjustment factor based on the new reading and the calibration data
    float AdjustmentLegR = ((leg_readingR - patient.legData.range) / patient.legData.range); // calculate the adjustment factor based on the new reading and the calibration data
    float AdjustmentHipL = ((hip_readingL - patient.hipData.range) / patient.hipData.range); // calculate the adjustment factor based on the new reading and the calibration data
    float AdjustmentHipR = ((hip_readingR - patient.hipData.range) / patient.hipData.range); // calculate the adjustment factor based on the new reading and the calibration data
    
    ExoState::State Exostate = Set_Phase(); 
    
    if (Exostate == ExoState::STANCE) {
        float Left = 0 - ((AdjustmentLegL + AdjustmentHipL) / 2.0); // Return to "Home" / Stance position
        float Right = 0 - ((AdjustmentLegR + AdjustmentHipR) / 2.0); // Return to "Home" / Stance position
        return MotorAdjustment{Left, Right, Left, Right}; // May change depending on direction !!!
    }
    
}



std::vector<int> RainbowGenerator(bool clockwise, int step){
    if (clockwise){ // Clockwise
        if (step = 1){ return {1,1,0,0};}
        if (step = 2){ return {0,1,1,0};}
        if (step = 3){ return {0,0,1,1};}
        if (step = 4){ return {1,0,0,1};}
    } 
    if (!clockwise){ // Counter-Clockwise
        if (step = 1){ return {1,0,0,1};}
        if (step = 2){ return {1,1,0,0};}
        if (step = 3){ return {0,1,1,0};}
        if (step = 4){ return {0,0,1,1};}
    }
    
}
// void MotorRotation(target){
//       const int  APOS = A1; // A+
//       const int  ANEG = A2; // A-
//       const int  BPOS = A3; // B+
//       const int  BNEG = A4; // B-

//     if Motor_Effort_Adjust < 0{ // If Clockwise
//         for (int i = 1; i <= 5; ++i){
//             [A, B, C, D] = RainbowGenerator(True, i)
//             analogWrite(A1, (A*Motor_Effort_Adjust))
//             analogWrite(A2, (B*Motor_Effort_Adjust))
//             analogWrite(A3, (C*Motor_Effort_Adjust))
//             analogWrite(A4, (D*Motor_Effort_Adjust))
//             if (i = 4){i = 0}
//             if (Motor_Effort_Adjust <=0.03){ // Stop if under 3%
//                 break;}
//         }
//     }
//     if Motor_Effort_Adjust >= 0{ // If Counter-Clockwise
//         for (int i = 1; i <= 5; ++i){
//             [A, B, C, D] = RainbowGenerator(False, i)
//             analogWrite(A1, (A*Motor_Effort_Adjust))
//             analogWrite(A2, (B*Motor_Effort_Adjust))
//             analogWrite(A3, (C*Motor_Effort_Adjust))
//             analogWrite(A4, (D*Motor_Effort_Adjust))
//             if (i = 4){i = 0}
//             if (Motor_Effort_Adjust <=0.03){ // Stop if under 3%
//                 break;}
//         }
//     }
// }


CalibrationData Pull_Archive_Data(std::string filename, std::filesystem::path folder) {

    CalibrationData data;
    data.name = filename.substr(0, filename.length() - 4); // Remove the .csv extension from the filename

    std::filesystem::path filePath = folder / filename;
    std::ifstream file(filePath);
    if (!file.is_open()) {
        std::cerr << "Error opening file in Pull_Archive_Data: " << filePath << std::endl;
        return CalibrationData{"Error: Failed to open file", 0.0f, 0.0f, 0.0f};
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
        return CalibrationData{"Error: No valid data", 0.0f, 0.0f, 0.0f};
    }

    data.min = *std::min_element(catalog.begin(), catalog.end());
    data.max = *std::max_element(catalog.begin(), catalog.end());
    data.range = data.max - data.min;

    std::cout << "Calibration Data for " << data.name << ": Min=" << data.min << ", Max=" << data.max << ", Range=" << data.range << std::endl;
    return data;
}
CalibrationData CalibratedFootSensor(std::string filename, std::filesystem::path folder) {
    
    CalibrationData footData; 
    
    std::cout << "Compiling Foot Data..." << std::endl;
    
    footData = Pull_Archive_Data(filename, folder);
    
    return footData;
}
CalibrationData CalibratedLegSensor(std::string filename, std::filesystem::path folder) {
    CalibrationData legData;
    std::cout << "Compiling Leg Data..." << std::endl;
    legData = Pull_Archive_Data(filename, folder);
    return legData;
}
CalibrationData CalibratedHipSensor(std::string filename, std::filesystem::path folder) {
    CalibrationData hipData;
    std::cout << "Compiling Hip Data..." << std::endl;
    hipData = Pull_Archive_Data(filename, folder);
    return hipData;
}

PatientCalibration Chart_Lookup(std::string patient_name){
    PatientCalibration patient;
    patient.patientName = patient_name;

    namespace fs = std::filesystem;
    fs::path folder = fs::path(".") / "Calibration_Data";
    for (const auto& entry : fs::directory_iterator(folder)) {
        if (entry.is_regular_file() && entry.path().filename().string().find(patient_name) != std::string::npos) {
            std::cout << "Found calibration file for patient: " << entry.path().filename() << std::endl;
            if (entry.path().filename().string().find("Foot") != std::string::npos) {
                patient.footData = CalibratedFootSensor(entry.path().filename().string(), folder);
            } else if (entry.path().filename().string().find("Leg") != std::string::npos) {
                patient.legData = CalibratedLegSensor(entry.path().filename().string(), folder);
            } else if (entry.path().filename().string().find("Hips") != std::string::npos) {
                patient.hipData = CalibratedHipSensor(entry.path().filename().string(), folder);
            }
        }
        
    }
    return patient;
}


void loop(){
    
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
    
    PatientCalibration patient = Chart_Lookup(patient_name);; // Received patient name, now check for calibration data

    while (true) {
        loop();
        // std::cout << "Patient: " << patient.patientName << " Legs: " << patient.legData.max << std::endl;
        std::cout << "Assisting patient's mobility... Press ENTER to exit." << std::endl;
        std::getline(std::cin, eBreak); // Wait for user to press ENTER
        MotorAdjustment adjustments = Motor_Effort_Adjust(patient);
        std::cout << "Motor Adjustments: LegL=" << adjustments.legAdjustmentL << ", LegR=" << adjustments.legAdjustmentR
                  << ", HipL=" << adjustments.hipAdjustmentL << ", HipR=" << adjustments.hipAdjustmentR << std::endl;
        if (eBreak.empty()) {
            std::cout << "Exiting..." << std::endl;
            return 0; // Exit the loop if user presses ENTER
        }
    }
}

