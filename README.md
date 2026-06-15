# T-Display-Distance-Calculator
Uses Google's Distance Matrix API to display driving time between addresses. It uses [Lilygo's T-Display ](https://lilygo.cc/en-us/products/t-display) to display that information with merely USB-C power or a 3.7v battery.
I recommend posting the T-Display on a wall so you can easily glance at it. You can use
[this model](https://www.printables.com/model/339237-lilygo-t-display-s3-without-header-pins-case) on printables if you'd like it to look nicer.

[![MIT License](https://img.shields.io/badge/License-MIT-green.svg)](https://choosealicense.com/licenses/mit/) ![Arduino IDE](https://img.shields.io/badge/Arduino%20IDE-%2300979D.svg?style=for-the-badge&logo=Arduino&logoColor=white)
<img width="2569" height="1501" alt="image" src="https://github.com/user-attachments/assets/61026688-9922-4aab-8db3-d5f118445a52" />


## Features

- Customizable addresses
- Support for differing modes of transport
- Low memory and power
- Customizable refresh timer


## Installation

- Download the .ino file and open it with Arduino IDE.
- Go to file, preferences, and set the additional board manager URL to:
```
https://espressif.github.io/arduino-esp32/package_esp32_index.json
```
- Select the Lilygo T-Display as the board.
- Download the following libraries:
```
TFT_eSPI by Bodmer
ArduinoJson by Benoit Blanchon
```

## Deployment

Configure the following fields in the .ino:
```
#define WIFI_SSID       "SSID"
#define WIFI_PASS       "PASSWORD"
#define GOOGLE_API_KEY  "Directions Matrix API Key"
#define ORIGIN          "123+S+Spring+Ave,Town,State"
#define DESTINATION     "123+S+Willow+Springs+Rd,Town,State"
```
To get the API key,
- Go to console.cloud.google.com
- Create a project → Enable the Distance Matrix API
- Go to Credentials → Create API Key
- Google gives $200/month free credit. At ~$5 per 1,000 requests, refreshing every 5 min costs about $4.32/month, making it within the free credit quota.

Upload the sketch and it will autofetch the time in minutes it takes to reach your destination.
## Contributing
 Contributions are always welcome!
 Create a pull request with an explanation of your code and proof that it functions properly if you have anything to add.
