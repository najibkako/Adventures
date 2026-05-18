#include <Arduino.h>
#include <WiFi.h>

// using constants to store WiFi login information
const char* wifiName = "eduroam";
const char* wifiPassword = "YOUR_PASSWORD_HERE";

// using String variables to store the current zone information
String zonePicked = "";
String zoneMessage = "";
String dangerLevel = "";

// using String variables to store possible enemies for each zone
String enemyOne = "";
String enemyTwo = "";
String enemyThree = "";
String enemySpawned = "";

// using a String variable to store the router/access point ID
String routerID = "";

// using a String variable to store the player's faction zone
String factionZone = "";

// using integer variables to store menu choices and random numbers
int userChoice = 0;
int spawnRoll = 0;

// using constants to control the size of the arrays
const int zoneCount = 6;
const int routersPerZone = 3;

// using an array to store all zone names
String zoneNames[zoneCount] = {
  "Library",
  "BRIC",
  "Engineering Building",
  "Japanese Garden",
  "Food Hall",
  "Arts, Letters, and Social Science"
};

// using an array to store all zone descriptions
String zoneMessages[zoneCount] = {
  "Quiet safe area where students can rest, study, and regroup.",
  "Creative area with technology and projects.",
  "This zone has the strongest machine enemies.",
  "Looks peaceful but strange enemies can appear.",
  "Busy zone with food-based monsters.",
  "This area has study-based enemies."
};

// using an array to store all danger levels
String dangerLevels[zoneCount] = {
  "Safe",
  "Medium",
  "High",
  "Medium",
  "Low",
  "Medium"
};

// using a 2D array to store three enemies for each zone
String enemyList[zoneCount][3] = {
  {"", "", ""},
  {"BRIC-1", "BRIC-2", "BRIC-3"},
  {"Engineering-1", "Engineering-2", "Engineering-3"},
  {"Garden-1", "Garden-2", "Garden-3"},
  {"Food-1", "Food-2", "Food-3"},
  {"ALSS-1", "ALSS-2", "ALSS-3"}
};

// using a 2D array to store multiple router BSSIDs for each zone
String zoneRouters[zoneCount][routersPerZone] = {
  {"AA:BB:CC:11:22:33", "AA:BB:CC:11:22:34", "AA:BB:CC:11:22:35"},
  {"AA:BB:CC:22:33:44", "AA:BB:CC:22:33:45", "AA:BB:CC:22:33:46"},
  {"AA:BB:CC:33:44:55", "AA:BB:CC:33:44:56", "AA:BB:CC:33:44:57"},
  {"AA:BB:CC:44:55:66", "AA:BB:CC:44:55:67", "AA:BB:CC:44:55:68"},
  {"AA:BB:CC:55:66:77", "AA:BB:CC:55:66:78", "AA:BB:CC:55:66:79"},
  {"AA:BB:CC:66:77:88", "AA:BB:CC:66:77:89", "AA:BB:CC:66:77:90"}
};

// using function prototypes so functions can be written later in the code
void connectToWiFi();
void chooseZoneFromRouter();
void loadZoneData(int zoneIndex);
void spawnEnemy();
void showZoneReport();
void showMenu();
void showDailyTasks();
void showWeeklyTasks();
void chooseFaction();
void showFaction();
void startRaid();
void defendFaction();
void visitLibrarySafeZone();

// using setup() to run code once when the board starts
void setup() {
  Serial.begin(115200);
  delay(1000);

  // using randomSeed() so random enemies are not always the same
  randomSeed(analogRead(0));

  // using Serial.println() to print the title
  Serial.println("Campus Adventure Zones");
  Serial.println("----------------------");

  // using a function call to connect to WiFi
  connectToWiFi();

  // using WiFi.BSSIDstr() to get the current router ID
  routerID = WiFi.BSSIDstr();

  // using a function call to match the router to a zone
  chooseZoneFromRouter();

  // using a function call to print the current zone
  showZoneReport();

  // using a function call to choose the faction zone
  chooseFaction();

  // using a function call to show menu options
  showMenu();
}

// using loop() to keep checking for user input
void loop() {
  // using Serial.available() to check if the user typed something
  if (Serial.available() > 0) {

    // using Serial.parseInt() to read the user's number choice
    userChoice = Serial.parseInt();

    // using if / else if statements to choose a menu action
    if (userChoice == 1) {

      // using WiFi.BSSIDstr() again to refresh the current router ID
      routerID = WiFi.BSSIDstr();

      // using a function call to update the zone
      chooseZoneFromRouter();

      // using a function call to show the zone report
      showZoneReport();
    }
    else if (userChoice == 2) {

      // using a function call to show daily tasks
      showDailyTasks();
    }
    else if (userChoice == 3) {

      // using a function call to show weekly tasks
      showWeeklyTasks();
    }
    else if (userChoice == 4) {

      // using a function call to start the raid system
      startRaid();
    }
    else if (userChoice == 5) {

      // using a function call to show the faction
      showFaction();
    }
    else if (userChoice == 6) {

      // using a function call to enter the safe zone
      visitLibrarySafeZone();
    }
    else {

      // using error handling for bad menu input
      Serial.println("That menu number does not exist.");
      Serial.println("Please enter a number from 1 to 6.");
    }

    // using a function call to show the menu again
    showMenu();
  }
}

// using a function to connect the ESP32 to WiFi
void connectToWiFi() {
  Serial.println();
  Serial.print("Connecting to WiFi: ");
  Serial.println(wifiName);

  // using WiFi.begin() to start the WiFi connection
  WiFi.begin(wifiName, wifiPassword);

  // using a while loop to wait until WiFi connects
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi connected!");

  // using WiFi.SSID() to show the connected network name
  Serial.print("SSID: ");
  Serial.println(WiFi.SSID());

  // using WiFi.BSSIDstr() to show the router/access point ID
  Serial.print("Router BSSID: ");
  Serial.println(WiFi.BSSIDstr());

  // using WiFi.RSSI() to show signal strength
  Serial.print("Signal Strength: ");
  Serial.println(WiFi.RSSI());
}

// using a function to choose the zone based on router BSSID
void chooseZoneFromRouter() {
  // using assignment statements to reset old values
  zonePicked = "";
  zoneMessage = "";
  dangerLevel = "";
  enemyOne = "";
  enemyTwo = "";
  enemyThree = "";
  enemySpawned = "";

  // using WiFi.BSSIDstr() to get the current router ID
  routerID = WiFi.BSSIDstr();

  // using a boolean variable to track if a zone was found
  bool zoneFound = false;

  // using a nested for loop to search every zone and router
  for (int zoneIndex = 0; zoneIndex < zoneCount; zoneIndex++) {

    // using an inner for loop to check each router inside one zone
    for (int routerIndex = 0; routerIndex < routersPerZone; routerIndex++) {

      // using an if statement to compare the current router to saved routers
      if (routerID == zoneRouters[zoneIndex][routerIndex]) {

        // using a function call to load the matching zone data
        loadZoneData(zoneIndex);

        // using a boolean update to remember that a zone was found
        zoneFound = true;
      }
    }
  }

  // using an if statement to handle unknown routers
  if (zoneFound == false) {
    zonePicked = "Unknown Zone";
    zoneMessage = "This router has not been added to the game yet.";
    dangerLevel = "Unknown";
  }

  // using an if statement to stop enemies from spawning in safe zones
  if (zonePicked != "Library" && zonePicked != "Unknown Zone") {
    spawnEnemy();
  }
}

// using a function with a parameter to load zone data from arrays
void loadZoneData(int zoneIndex) {
  // using array indexes to copy zone information into current variables
  zonePicked = zoneNames[zoneIndex];
  zoneMessage = zoneMessages[zoneIndex];
  dangerLevel = dangerLevels[zoneIndex];

  // using 2D array indexes to copy enemy names
  enemyOne = enemyList[zoneIndex][0];
  enemyTwo = enemyList[zoneIndex][1];
  enemyThree = enemyList[zoneIndex][2];
}

// using a function to randomly choose an enemy
void spawnEnemy() {
  // using random() to pick a number from 1 to 3
  spawnRoll = random(1, 4);

  // using if / else if / else to choose enemy by random number
  if (spawnRoll == 1) {
    enemySpawned = enemyOne;
  }
  else if (spawnRoll == 2) {
    enemySpawned = enemyTwo;
  }
  else {
    enemySpawned = enemyThree;
  }
}

// using a function to print the current zone report
void showZoneReport() {
  Serial.println();
  Serial.println("----- Zone Report -----");

  // using Serial.print() and Serial.println() to display WiFi and zone data
  Serial.print("WiFi Network: ");
  Serial.println(WiFi.SSID());

  Serial.print("Router BSSID: ");
  Serial.println(routerID);

  Serial.print("Zone: ");
  Serial.println(zonePicked);

  Serial.print("Description: ");
  Serial.println(zoneMessage);

  Serial.print("Danger Level: ");
  Serial.println(dangerLevel);

  // using if statements to change the report based on zone type
  if (zonePicked == "Library") {
    Serial.println("Enemy Spawned: None");
    Serial.println("The Library is a safe zone.");
  }
  else if (zonePicked == "Unknown Zone") {
    Serial.println("Enemy Spawned: None");
    Serial.println("Add this router BSSID to the code.");
  }
  else {
    Serial.print("Enemy Spawned: ");
    Serial.println(enemySpawned);
  }

  Serial.println("-----------------------");
}

// using a function to print the main menu
void showMenu() {
  Serial.println();
  Serial.println("----- Main Menu -----");
  Serial.println("1 - Check Current Zone");
  Serial.println("2 - View Daily Tasks");
  Serial.println("3 - View Weekly Tasks");
  Serial.println("4 - Start Raid");
  Serial.println("5 - View Faction");
  Serial.println("6 - Visit Library Safe Zone");
  Serial.println();
  Serial.println("Enter a menu number:");
}

// using a function to print daily tasks
void showDailyTasks() {
  Serial.println();
  Serial.println("----- Daily Tasks -----");

  Serial.println("1. Check your current campus zone.");
  Serial.println("2. Visit your faction zone.");
  Serial.println("3. Defend your faction one time.");
  Serial.println("4. Visit the Library Safe Zone.");

  Serial.println("-----------------------");
}

// using a function to print weekly tasks
void showWeeklyTasks() {
  Serial.println();
  Serial.println("----- Weekly Tasks -----");

  Serial.println("1. Visit three different campus zones.");
  Serial.println("2. Complete one raid.");
  Serial.println("3. Defend your faction three times.");
  Serial.println("4. Return to the Library to recover.");

  Serial.println("------------------------");
}

// using a function to choose a faction based on the current zone
void chooseFaction() {
  Serial.println();
  Serial.println("----- Choose Your Faction -----");
  Serial.println("Your faction is the zone you defend.");
  Serial.println("The Library cannot be a faction because it is safe.");
  Serial.println();

  // using if statements to stop invalid faction choices
  if (zonePicked == "Library") {
    Serial.println("You are in the Library.");
    Serial.println("Library is a safe zone, so it cannot be your faction.");
    Serial.println("Move to another zone and check again.");
    factionZone = "None";
  }
  else if (zonePicked == "Unknown Zone") {
    Serial.println("Your current router is unknown.");
    Serial.println("Add this BSSID to the code before choosing a faction.");
    factionZone = "None";
  }
  else {
    // using assignment to save the current zone as the faction
    factionZone = zonePicked;

    Serial.print("Faction chosen: ");
    Serial.println(factionZone);

    Serial.print("From now on, you defend ");
    Serial.print(factionZone);
    Serial.println(" during raids.");
  }

  Serial.println("-------------------------------");
}

// using a function to print faction information
void showFaction() {
  Serial.println();
  Serial.println("----- Your Faction -----");

  // using if statements to check whether the player has a faction
  if (factionZone == "" || factionZone == "None") {
    Serial.println("You do not have a faction yet.");
    Serial.println("Go to a non-Library zone to choose one.");
  }
  else {
    Serial.print("Faction Zone: ");
    Serial.println(factionZone);

    Serial.print("Your job: Defend ");
    Serial.println(factionZone);

    Serial.println("Safe Zone: Library");
  }

  Serial.println("------------------------");
}

// using a function to run the raid event
void startRaid() {
  Serial.println();
  Serial.println("----- Raid Alert -----");

  // using an if statement to make sure a faction exists
  if (factionZone == "" || factionZone == "None") {
    Serial.println("You need a faction before starting a raid.");
    Serial.println("Go to a non-Library zone first.");
    return;
  }

  Serial.print("Your faction zone, ");
  Serial.print(factionZone);
  Serial.println(", is under attack!");

  Serial.println();
  Serial.println("Raid Choices:");
  Serial.println("1 - Defend your faction");
  Serial.println("2 - Retreat to Library Safe Zone");

  // using a boolean variable to keep the raid menu running until a choice is made
  bool raidChoicePicked = false;

  // using a while loop to wait for a valid raid choice
  while (raidChoicePicked == false) {

    // using Serial.available() to check for raid input
    if (Serial.available() > 0) {

      // using Serial.parseInt() to read the raid choice
      int raidNumber = Serial.parseInt();

      // using if / else if statements to run the raid choice
      if (raidNumber == 1) {
        defendFaction();
        raidChoicePicked = true;
      }
      else if (raidNumber == 2) {
        visitLibrarySafeZone();
        raidChoicePicked = true;
      }
      else {
        Serial.println("Invalid raid choice.");
        Serial.println("Please enter 1 or 2.");
      }
    }
  }

  Serial.println("Raid ended.");
  Serial.println("----------------------");
}

// using a function to defend the player's faction
void defendFaction() {
  Serial.println();
  Serial.println("----- Defending Faction -----");

  Serial.print("You run to ");
  Serial.print(factionZone);
  Serial.println(" to defend it.");

  Serial.println("You hold the zone.");
  Serial.println("Your faction is protected.");

  Serial.println("-----------------------------");
}

// using a function to make the Library act as a safe zone
void visitLibrarySafeZone() {
  Serial.println();
  Serial.println("----- Library Safe Zone -----");

  Serial.println("You enter the Library.");
  Serial.println("The Library is quiet and protected.");
  Serial.println("No enemies can spawn here.");
  Serial.println("No raids can happen here.");
  Serial.println("You can rest, plan, study, and regroup.");

  Serial.println("-----------------------------");
}