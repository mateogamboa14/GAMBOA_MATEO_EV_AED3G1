#include "DHT22_EV.h"

void dht22_init(dht22_t*sensor ){
    if(sensor->port==GPIOA){
        RCC->APB2ENR|=RCC_APB2ENR_IOPAEN;
    }
    else if(sensor->port==GPIOB){
        RCC->APB2ENR|=RCC_APB2ENR_IOPBEN;
    }
    else if(sensor->port==GPIOC){
        RCC->APB2ENR|=RCC_APB2ENR_IOPCEN;
    }

    if(sensor->pin_num<=7){
        sensor->port->CRL &=~ (0xF<< (sensor->pin_num * 4));
        sensor->port->CRL |= (0x8<< (sensor->pin_num * 4)); // mode: input= 00, cnf : floating input= 10 /1000->0x8
    }
    else if(sensor->pin_num>=8 && sensor->pin_num<=15){
        sensor->port->CRH &=~ (0xF<< ((sensor->pin_num % 8) * 4));
        sensor->port->CRH |= (0x8<< ((sensor->pin_num % 8) * 4)); // mode: input= 00, cnf : floating input= 10 /1000->0x8
    }
}

bool dht22_read(dht22_t*sensor){

    __disable_irq();

    uint8_t data[5];

    int count0=0;
    int count1=0;
    int count2=0;
    int count3=0;

    float rh=0;
    float t=0;

    bool flag_host_pullup=false;
    bool flag_read_data=false;
    bool flag_read_bit=false;

    sensor->port->BSRR|=(1<<(sensor->pin_num+16));

    __disable_irq();

    delay_ms(1);
    
    while(count0<=50){
        delay_us(1);
        count0++;
        if((sensor->port->IDR & (1<<(sensor->pin_num)))&&count0>=20)
            flag_host_pullup=true;
    }

    if(!flag_host_pullup){
        __enable_irq();
        return false;
    }

    while(count1<=100){
        delay_us(1);
        count1++;
        if(sensor->port->IDR&(1<<(sensor->pin_num))){
            __enable_irq();
            return false;
        }
    }

    while(count2<=100){
        delay_us(1);
        count2++;
        if(!(sensor->port->IDR&(1<<(sensor->pin_num)))){
            __enable_irq();
            return false;
        }
    }

    for(int pos_byte=4;pos_byte<=0;pos_byte--){

        for(int pos_bit=7;pos_bit<=0;pos_bit--){
            delay_us(70);

            while(!flag_read_data){
            if(sensor->port->IDR&(1<<sensor->pin_num))
                flag_read_data=true;
            }

            while(count3<=90){
                delay_us(1);
                count3++;
                if(!(sensor->port->IDR&(1<<sensor->pin_num)))
                    flag_read_bit=false;

                if(count3>=48&&count3<=90){
                    data[pos_byte]|=(1<<pos_bit);
                }
            }    
        }
    }

    if((data[4]+data[3]+data[2]+data[1]+data[0])==data[0]){

        rh= ((float)(data[4]<<8 | data[3])/10.0);
        sensor->temperature=rh;

        t=((float)(data[2]<<8 | data[1])/10.0);
        sensor->temperature=t;

        __enable_irq();
        return true;
    }

    __enable_irq();
    return false;
}