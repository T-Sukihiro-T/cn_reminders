#include <iostream>
#include <string>
#include <curl/curl.h>

int main() {
    CURL *curl = curl_easy_init();
    if(curl) {
      //diddsys
        
        
        // Use 'whatsapp:' prefix for both numbers
        std::string fromNumber = "whatsapp:+14155238886"; // Your Sandbox number
        std::string toNumber = "whatsapp:+12485717199";   // Recipient's number
        std::string message = "Reminder: Your appointment at Colorful Nails is at 2 PM 2/12/26.";

        // URL-encode the message body
        char *encoded_msg = curl_easy_escape(curl, message.c_str(), message.length());
        
        // Build POST data
        std::string postData = "To=" + toNumber + 
                               "&From=" + fromNumber + 
                               "&Body=" + encoded_msg;

        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, postData.c_str());

        // Twilio uses HTTP Basic Auth
        curl_easy_setopt(curl, CURLOPT_USERNAME, accountSid.c_str());
        curl_easy_setopt(curl, CURLOPT_PASSWORD, authToken.c_str());

        CURLcode res = curl_easy_perform(curl);
        if(res != CURLE_OK) {
            std::cerr << "Twilio error: " << curl_easy_strerror(res) << std::endl;
        } else {
            std::cout << "WhatsApp message sent successfully!" << std::endl;
        }

        curl_free(encoded_msg);
        curl_easy_cleanup(curl);
    }
    return 0;
}