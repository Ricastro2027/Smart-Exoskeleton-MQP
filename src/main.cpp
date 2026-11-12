#include "Arduino.h"
#include "PinConfig.h"
#include "SystemState.h"
#include "SafetyManager.h"
import csv

// Sensor-only bench monitor. This firmware does NOT control motor drivers.
// E-stop is not wired/configured yet; a separate hardware safety circuit is mandatory.
SafetyManager safety;
ExoState state = ExoState::BOOT;

void setup() {
  Serial.begin(115200);
  pinMode(Pins::ENABLE_BUTTON, INPUT_PULLUP);
  analogReadResolution(12);
  safety.begin();
  state = ExoState::WAIT_FOR_START;
}

void loop() {
  // A fault, once latched, prevents progression. No motor outputs exist.
  if (safety.faulted()) state = ExoState::FAULT;
  static uint32_t lastPrint = 0;
  if (millis() - lastPrint >= 100) {
    lastPrint = millis();
    Serial.print("state=");
    Serial.print(stateName(state));
    Serial.print(", motor_permission=");
    Serial.print(safety.motorPermission() ? 1 : 0);
    Serial.print(", hipL_raw=");
    Serial.print(analogRead(Pins::POT_HIP_LEFT));
    Serial.print(", kneeL_raw=");
    Serial.print(analogRead(Pins::POT_KNEE_LEFT));
    Serial.print(", hipR_raw=");
    Serial.print(analogRead(Pins::POT_HIP_RIGHT));
    Serial.print(", kneeR_raw=");
    Serial.print(analogRead(Pins::POT_KNEE_RIGHT));
    Serial.print(", start_pressed=");
    Serial.println(digitalRead(Pins::ENABLE_BUTTON) == LOW ? 1 : 0);
  }


}

void Set_Phase(){
    FSR1 = analogRead(FSR1_PIN); %read the FSR sensor value
    FSR2 = analogRead(FSR2_PIN); %read the FSR sensor value
    FSR_Threshold = 100; %set the threshold for FSR readings

    if(csv.read("Calibration_Leg.csv")== null){ % IF no calibration data exists, calibrate the FSR readings
        Calculate_Leg_Range(); % Calibrate the FSR Readings 

    } elseif(FSR1 > FSR_Threshold && FSR2 > FSR_Threshold) {
        state = ExoState::STANCE; % Both FSRs are pressed, set state to STANCE

    } elseif(FSR1 < FSR_Threshold && FSR2 > FSR_Threshold) {
        state = ExoState::LEFT; % Left FS is pressed, set state to LEFT

    } elseif(FSR1 > FSR_Threshold && FSR2 < FSR_Threshold) {
        state = ExoState::RIGHT; % Right FSR is pressed, set state to RIGHT
        
    } else {
        state = ExoState::TRANSITION; % One FSR is pressed and the other is not, set state to TRANSITION
    }
}


void Motor_Effort_Adjust() {

    archive = csv.read("Calibration_Leg.csv") %read the calibration data from the CSV file
    new_reading = analogRead(LEG_PIN); %read the FSR sensor value
    
    Adjustment = (new_reading - archive.min) / archive.range; % calculate the adjustment factor based on the new reading and the calibration data

    if (state == ExoState::STANCE){
        Motor_Effort = Motor_Effort + Adjustment; % Increase motor output
    }
}
void New_Archive(String filename, float catalog[], float range, float min, float max){
            row = pd.DataFrame([{
                "Catalog": catalog,
                "range": range,
                "max": max,
                "min": min
            }])

            file_exists = os.path.exists(filename)

            row.to_csv(
                filename,
                mode="a",
                header=not file_exists,
                index=False
            )
}

void Calibration_Record(pin) { % Calibrate the FSR Readings 
    %% LEG_PIN = A0; %define the FSR pin

    catalog = [];
    if len(catalog) >= 100 {
        return catalog; %return the catalog if it has 100 readings
    } else{
      Reading = analogRead(pin); %read the FSR sensor value
      catalog.append(Reading); % Add reading to the catalog
    }
  }

void Calculate_Leg_Range() { % Calibrate the FSR Readings 
    catalog = Calibration_Record(LEG_PIN); %call the Calibration_Record function to get the readings

    if len(catalog) <= 99 {
        println("Calibration failed/incomplete.");
        return 0; % return 0 if there are no readings
    } else {
        min = min(catalog); %find the minimum reading
        max = max(catalog); %find the maximum reading
        range = (max - min); %calculate the range of analog readings
        New_Archive("Calibration_Leg.csv", catalog, range, min, max); %archive the calibration data
        return range;
    }
}