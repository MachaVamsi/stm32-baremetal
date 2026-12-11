/*
 * RCC_config.hpp
 *
 *  Created on: Aug 30, 2026
 *      Author: vamsi
 */

#ifndef RCC_CONFIG_HPP_
#define RCC_CONFIG_HPP_

//RCC Base Class
class RCC_Config {
public:
	void enableGPIO(char port);
	void enableUSART2();
};



#endif /* RCC_CONFIG_HPP_ */
