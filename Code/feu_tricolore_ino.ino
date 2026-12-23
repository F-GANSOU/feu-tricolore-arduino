const int VV = 8;   // Voyant Vert Voitures
const int VO = 9;   // Voyant Orange Voitures
const int VR = 10;  // Voyant Rouge Voitures
const int VRP = 11; // Voyant Rouge Piétons
const int VVP = 12; // Voyant Vert Piétons
const int DCY = 2;  // Départ Cycle
const int SortieModePrioritaire = 4;  // d : sortie du mode prioritaire
const int EntreeModePrioritaire = 3;  // c : entrée en mode prioritaire
const int CapteurDePresence = 5;      // C1 : capteur de présence (pull-down)
const int VP = 7;   // Voyant capteur de Présence


void setup() {
  pinMode(VV, OUTPUT);
  pinMode(VO, OUTPUT);
  pinMode(VR, OUTPUT);
  pinMode(VRP, OUTPUT);
  pinMode(VVP, OUTPUT);
  pinMode(DCY, INPUT);
  pinMode(SortieModePrioritaire, INPUT);
  pinMode(EntreeModePrioritaire, INPUT);
  pinMode(CapteurDePresence, INPUT);
  pinMode(VP, OUTPUT);
}

int etape = 1;
unsigned long debutEtape = 0;

void loop()
{
  switch (etape)
  {
  case 1: // Attente départ cycle
    if (digitalRead(DCY) == LOW)
    {
      etape = 2;
      debutEtape = millis();
    }
    break;

  case 2: // Vert voitures + rouge piétons
    digitalWrite(VV, HIGH);
    digitalWrite(VRP, HIGH);
    if (millis() - debutEtape >= 3000)
    {
      digitalWrite(VV, LOW);
      debutEtape = millis();
      etape = 3;
    }
    if (digitalRead(EntreeModePrioritaire) == LOW)
    {
      digitalWrite(VV, LOW);
      debutEtape = millis();   // CORRIGÉ : l'orange prioritaire dure bien 3 s
      etape = 7;
    }
    break;

  case 3: // Orange voitures
    digitalWrite(VO, HIGH);
    if (millis() - debutEtape >= 3000)
    {
      digitalWrite(VO, LOW);
      debutEtape = millis();
      etape = 4;
    }
    if (digitalRead(EntreeModePrioritaire) == LOW)
    {
      digitalWrite(VO, LOW);
      debutEtape = millis();   // CORRIGÉ : le rouge prioritaire dure bien 3 s
      etape = 9;               // CORRIGÉ : 8 -> 9 (une seule étape rouge)
    }
    break;

  case 4: // Rouge voitures, piétons encore au rouge
    digitalWrite(VR, HIGH);
    if (millis() - debutEtape >= 3000)
    {
      digitalWrite(VRP, LOW);
      debutEtape = millis();
      etape = 5;
    }
    if (digitalRead(EntreeModePrioritaire) == LOW)
    {
      // CORRIGÉ : VR reste allumé (plus de digitalWrite(VR, LOW) ici)
      debutEtape = millis();
      etape = 9;               // CORRIGÉ : 8 -> 9 (une seule étape rouge)
    }
    break;

  case 5: // Vert piétons (cycle normal)
    digitalWrite(VVP, HIGH);
    if (millis() - debutEtape >= 3000)
    {
      digitalWrite(VRP, HIGH);
      digitalWrite(VVP, LOW);
      debutEtape = millis();
      etape = 6;
    }
    if (digitalRead(EntreeModePrioritaire) == LOW)
    {
      debutEtape = millis();
      etape = 10;
    }
    break;

  case 6: // Dégagement : rouge voitures + rouge piétons pendant 3 s
    if (millis() - debutEtape >= 3000)
    {
      digitalWrite(VR, LOW);
      debutEtape = millis();
      etape = 2;
    }
    break;

  case 7: // Orange prioritaire
    digitalWrite(VO, HIGH);
    if (millis() - debutEtape >= 3000)
    {
      digitalWrite(VO, LOW);
      debutEtape = millis();
      etape = 9;               // CORRIGÉ : 8 -> 9 (le case 8 est supprimé)
    }
    break;

  // CORRIGÉ : case 8 supprimé (il doublait le rouge prioritaire : 6 s au lieu de 3 s)

  case 9: // Rouge prioritaire (dégagement avant le vert piéton)
    digitalWrite(VR, HIGH);
    if (millis() - debutEtape >= 3000)
    {
      debutEtape = millis();
      etape = 10;
    }
    break;

  case 10: // Vert piétons prioritaire
    digitalWrite(VRP, LOW);
    digitalWrite(VVP, HIGH);
    // CORRIGÉ : parenthèses ajoutées pour rendre les 3 conditions de sortie lisibles
    if ((digitalRead(CapteurDePresence) == LOW && millis() - debutEtape >= 30000) ||
        (digitalRead(CapteurDePresence) == LOW && digitalRead(SortieModePrioritaire) == LOW) ||
        (digitalRead(CapteurDePresence) == HIGH && millis() - debutEtape >= 50000))
    {
      digitalWrite(VR, LOW);
      digitalWrite(VVP, LOW);
      debutEtape = millis();
      etape = 2;
    }
    break;
  }

  // Voyant de présence : suit le capteur à tout moment (VP = C1)
  if (digitalRead(CapteurDePresence) == HIGH)
  {
    digitalWrite(VP, HIGH);
  }
  else
  {
    digitalWrite(VP, LOW);
  }
}