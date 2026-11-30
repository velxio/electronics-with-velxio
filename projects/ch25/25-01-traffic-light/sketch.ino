// A pedestrian crossing: a traffic light as a state machine
const int RED = 13, YELLOW = 12, GREEN = 11, WALK = 10, BUTTON = 2;
enum State { CARS_GO, CARS_SLOW, WALK_ON, WALK_END };
State state;
unsigned long since;            // when the current state began (ms)
bool waiting = false;           // a pedestrian has pressed the button

void enter(State next) {        // change state and set the lights
  state = next;
  since = millis();
  bool cross = (state == WALK_ON || state == WALK_END);
  digitalWrite(GREEN, state == CARS_GO);
  digitalWrite(YELLOW, state == CARS_SLOW);
  digitalWrite(RED, cross);
  digitalWrite(WALK, cross);
}

void setup() {
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  pinMode(GREEN, OUTPUT);
  pinMode(WALK, OUTPUT);
  pinMode(BUTTON, INPUT_PULLUP);
  enter(CARS_GO);
}

void loop() {
  unsigned long t = millis() - since;       // time in this state
  if (digitalRead(BUTTON) == LOW) waiting = true;
  switch (state) {
    case CARS_GO:   if (waiting && t >= 5000) enter(CARS_SLOW); break;
    case CARS_SLOW: if (t >= 2000) enter(WALK_ON); break;
    case WALK_ON:   if (t >= 5000) enter(WALK_END); break;
    case WALK_END:
      if (t >= 3000) { waiting = false; enter(CARS_GO); }
      else digitalWrite(WALK, (t / 250) % 2 == 1);   // the walk light blinks
      break;
  }
}
