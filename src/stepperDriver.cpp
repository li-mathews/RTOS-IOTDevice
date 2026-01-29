#include "iotHeaders.hpp"

void controlStepper(int i){
int steps = 0;
switch(i){
	case 0:
	while(steps < 512){
		//for(i = 0; i < 512; i++){
	for(int j = 0; j < 8; j++){
		printf("%d\n", j);
		switch(j){
		case 0:
		/*gpio_clr_mask(mask);
			mask = 0b00000000000000000010000000000000;
			gpio_set_mask(mask);*/
		digitalWrite(IN1, HIGH);
		digitalWrite(IN2, LOW);
		digitalWrite(IN3, LOW);
		digitalWrite(IN4, LOW);

		// gpio_put(IN1, 1); 
		// gpio_put(IN2, 0);
		// gpio_put(IN3, 0);
		// gpio_put(IN4, 0);
		break;
		
		case 1:
		/*gpio_clr_mask(mask);
			mask = 0b00000000000000000011000000000000;
			gpio_set_mask(mask);*/
		digitalWrite(IN1, HIGH);
		digitalWrite(IN2, HIGH);
		digitalWrite(IN3, LOW);
		digitalWrite(IN4, LOW);

		// gpio_put(IN1, 1);
		// gpio_put(IN2, 1);
		// gpio_put(IN3, 0);
		// gpio_put(IN4, 0);
		steps++;
		break;
		
		case 2:
		/*gpio_clr_mask(mask);
			mask = 0b00000000000000000001000000000000;
			gpio_set_mask(mask);*/
		digitalWrite(IN1, LOW);
		digitalWrite(IN2, HIGH);
		digitalWrite(IN3, LOW);
		digitalWrite(IN4, LOW);

		// gpio_put(IN1, 0);
		// gpio_put(IN2, 1);
		// gpio_put(IN3, 0);
		// gpio_put(IN4, 0);
		break;
		case 3:
		/*gpio_clr_mask(mask);
			mask = 0b00000001000000000001000000000000;
			gpio_set_mask(mask);*/
		digitalWrite(IN1, LOW);
		digitalWrite(IN2, HIGH);
		digitalWrite(IN3, HIGH);
		digitalWrite(IN4, LOW);

		// gpio_put(IN1, 0);
		// gpio_put(IN2, 1);
		// gpio_put(IN3, 1);
		// gpio_put(IN4, 0);
		steps++;
		break;
		case 4:
		/*gpio_clr_mask(mask);
			mask = 0b00000001000000000000000000000000;
			gpio_set_mask(mask);*/
		digitalWrite(IN1, LOW);
		digitalWrite(IN2, LOW);
		digitalWrite(IN3, HIGH);
		digitalWrite(IN4, LOW);

		// gpio_put(IN1, 0);
		// gpio_put(IN2, 0);
		// gpio_put(IN3, 1);
		// gpio_put(IN4, 0);
		break;
		case 5:
		digitalWrite(IN1, LOW);
		digitalWrite(IN2, LOW);
		digitalWrite(IN3, HIGH);
		digitalWrite(IN4, HIGH);

		// gpio_put(IN1, 0);
		// gpio_put(IN2, 0);
		// gpio_put(IN3, 1);
		// gpio_put(IN4, 1);
		steps++;
		break;
		case 6:
		digitalWrite(IN1, LOW);
		digitalWrite(IN2, LOW);
		digitalWrite(IN3, LOW);
		digitalWrite(IN4, HIGH);

		// gpio_put(IN1, 0);
		// gpio_put(IN2, 0);
		// gpio_put(IN3, 0);
		// gpio_put(IN4, 1);
		break;
		case 7:
		digitalWrite(IN1, HIGH);
		digitalWrite(IN2, LOW);
		digitalWrite(IN3, LOW);
		digitalWrite(IN4, HIGH);

		// gpio_put(IN1, 1);
		// gpio_put(IN2, 0);
		// gpio_put(IN3, 0);
		// gpio_put(IN4, 1);
		steps++;
		break;
		default:
		Serial.println("Issue in Stepper Motor Driver\n");
		digitalWrite(IN1, LOW);
		digitalWrite(IN2, LOW);
		digitalWrite(IN3, LOW);
		digitalWrite(IN4, LOW);

		// gpio_put(IN1, 0);
		// gpio_put(IN2, 0);
		// gpio_put(IN3, 0);
		// gpio_put(IN4, 0);
		}
		//printf("1 tick\n");
		//busyWait();
		delay(1);
		//sleep_ms(1);
		}
		//sleep_ms(1);
		}
	break;
case 1:
while(steps < 512){
    //for(i = 0; i < 512; i++){
  for(int j = 0; j < 8; j++){
	printf("%d\n", j);
	switch(j){
	case 0:
	  /*gpio_clr_mask(mask);
	    mask = 0b00000000000000000010000000000000;
	    gpio_set_mask(mask);*/
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);

	  // gpio_put(IN1, 1); 
	  // gpio_put(IN2, 0);
	  // gpio_put(IN3, 0);
	  // gpio_put(IN4, 0);
	  break;
	  
	case 1:
	  /*gpio_clr_mask(mask);
	    mask = 0b00000000000000000011000000000000;
	    gpio_set_mask(mask);*/
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, HIGH);

	  // gpio_put(IN1, 1);
	  // gpio_put(IN2, 1);
	  // gpio_put(IN3, 0);
	  // gpio_put(IN4, 0);
	  steps++;
	  break;
	  
	case 2:
	  /*gpio_clr_mask(mask);
	    mask = 0b00000000000000000001000000000000;
	    gpio_set_mask(mask);*/
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);

	  // gpio_put(IN1, 0);
	  // gpio_put(IN2, 1);
	  // gpio_put(IN3, 0);
	  // gpio_put(IN4, 0);
	  break;
	case 3:
	  /*gpio_clr_mask(mask);
	    mask = 0b00000001000000000001000000000000;
	    gpio_set_mask(mask);*/
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);

	  // gpio_put(IN1, 0);
	  // gpio_put(IN2, 1);
	  // gpio_put(IN3, 1);
	  // gpio_put(IN4, 0);
	  steps++;
	  break;
	case 4:
	  /*gpio_clr_mask(mask);
	    mask = 0b00000001000000000000000000000000;
	    gpio_set_mask(mask);*/
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);

	  // gpio_put(IN1, 0);
	  // gpio_put(IN2, 0);
	  // gpio_put(IN3, 1);
	  // gpio_put(IN4, 0);
	  break;
	case 5:
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);

	  // gpio_put(IN1, 0);
	  // gpio_put(IN2, 0);
	  // gpio_put(IN3, 1);
	  // gpio_put(IN4, 1);
	  steps++;
	  break;
	case 6:
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);

	  // gpio_put(IN1, 0);
	  // gpio_put(IN2, 0);
	  // gpio_put(IN3, 0);
	  // gpio_put(IN4, 1);
	  break;
	case 7:
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);

	  // gpio_put(IN1, 1);
	  // gpio_put(IN2, 0);
	  // gpio_put(IN3, 0);
	  // gpio_put(IN4, 1);
	  steps++;
	  break;
	default:
    Serial.println("Issue in Stepper Motor Driver\n");
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);

	  // gpio_put(IN1, 0);
	  // gpio_put(IN2, 0);
	  // gpio_put(IN3, 0);
	  // gpio_put(IN4, 0);
	}
	//printf("1 tick\n");
	//busyWait();
    delay(1);
	//sleep_ms(1);
      }
      //sleep_ms(1);
    }
break;
default:
Serial.println("Incorrect input to stepperDriver.\n");
	}
}