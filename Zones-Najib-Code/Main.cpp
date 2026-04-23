
// Ignore LITERALLY EVERYTHING, im starting from scratch again to get the "wifi" stuff
//  in there so you dont pick a zone but a zone is picked based off where you are. 


String zonePicked = "";
String zoneMessage = "";
String dangerLevel = "";

String enemyOne = "";
String enemyTwo = "";
String enemyThree = "";
String enemySpawned = "";

int userChoice = 0;
int spawnRoll = 0;

void setup() {
  Serial.begin(115200);
  delay(1000);

  // used so the random monster is not always the same
  randomSeed(analogRead(0));

  Serial.println("Campus Adventure Zones");
  Serial.println("----------------------");
  Serial.println("Pick the zone you are in:");
  Serial.println("1 - Library");
  Serial.println("2 - BRIC");
  Serial.println("3 - Engineering Building");
  Serial.println("4 - Japanese Garden");
  Serial.println("5 - Food Hall");
  Serial.println("6 - Arts, Letters, and Social Science");
  Serial.println();
}

void loop() {
  if (Serial.available() > 0) {
    userChoice = Serial.parseInt();

    // reset old values before choosing new zone
    zonePicked = "";
    zoneMessage = "";
    dangerLevel = "";
    enemyOne = "";
    enemyTwo = "";
    enemyThree = "";
    enemySpawned = "";

    switch (userChoice) {
      case 1:
        zonePicked = "Library";
        zoneMessage = "Quiet area with lots of hidden corners.";
        dangerLevel = "Low";
        enemyOne = "Library-1";
        enemyTwo = "Library-2";
        enemyThree = "Library-3";
        break;

      case 2:
        zonePicked = "BRIC";
        zoneMessage = "Creative area with technology and projects.";
        dangerLevel = "Medium";
        enemyOne = "BRIC-1";
        enemyTwo = "BRIC-2";
        enemyThree = "BRIC-3";
        break;

      case 3:
        zonePicked = "Engineering Building";
        zoneMessage = "This zone has the strongest machine enemies.";
        dangerLevel = "High";
        enemyOne = "Engineering-1";
        enemyTwo = "Engineering-2";
        enemyThree = "Engineering-3";
        break;

      case 4:
        zonePicked = "Japanese Garden";
        zoneMessage = "Looks peaceful but strange enemies can appear.";
        dangerLevel = "Medium";
        enemyOne = "Garden-1";
        enemyTwo = "Garden-2";
        enemyThree = "Garden-3";
        break;

      case 5:
        zonePicked = "Food Hall";
        zoneMessage = "Busy zone with food-based monsters.";
        dangerLevel = "Low";
        enemyOne = "Food-1";
        enemyTwo = "Food-2";
        enemyThree = "Food-3";
        break;

      case 6:
        zonePicked = "Arts, Letters, and Social Science";
        zoneMessage = "This area has study-based enemies.";
        dangerLevel = "Medium";
        enemyOne = "ALSS-1";
        enemyTwo = "ALSS-2";
        enemyThree = "ALSS-3";
        break;

      default:
        Serial.println("That zone number does not exist.");
        Serial.println("Please enter a number from 1 to 6.");
        Serial.println();
        return;
    }

    // random number from 1 to 3
    spawnRoll = random(1, 4);

    if (spawnRoll == 1) {
      enemySpawned = enemyOne;
    }
    else if (spawnRoll == 2) {
      enemySpawned = enemyTwo;
    }
    else {
      enemySpawned = enemyThree;
    }

    Serial.println("----- Zone Report -----");
    Serial.print("Zone: ");
    Serial.println(zonePicked);

    Serial.print("Description: ");
    Serial.println(zoneMessage);

    Serial.print("Danger Level: ");
    Serial.println(dangerLevel);

    Serial.print("Enemy Spawned: ");
    Serial.println(enemySpawned);

    Serial.println();
    Serial.println("Choose another zone:");
    Serial.println("1 - Library");
    Serial.println("2 - BRIC");
    Serial.println("3 - Engineering Building");
    Serial.println("4 - Japanese Garden");
    Serial.println("5 - Food Hall");
    Serial.println("6 - Arts, Letters, and Social Science");
    Serial.println();
  }
}