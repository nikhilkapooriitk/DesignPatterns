#include <string>
#include <map>
#include <vector>
#include "PaymentInterface.h"

enum class PaymentMethod {
    UPI,
    CARD,
    PAYPAL
};

enum class CustomerType {
    REGULAR,
    PREMIUM,
    CORPORATE
};

enum class DeliveryOption {
    STANDARD,
    EXPRESS,
    STORE_PICKUP
};

// singleton class which will be responsible to store global customer ids and order ids
class IdGenerator {
public:
    static IdGenerator& getInstance();

    std::string getNextCustomerId();

    std::string getNextOrderId();

private:
    IdGenerator() = default;
    ~IdGenerator() = default;
    IdGenerator(const IdGenerator&) = delete;
    IdGenerator& operator=(const IdGenerator&) = delete;

    int availableCustomerIdNumber = 0;
    int availableOrderIdNumber = 0;
};

class Cart {
public:
    void addItem(const std::string& item, float price);
    void removeItem(const std::string& item);
    void checkoutCart();
    void calculateTotal();
private:
    std::map<std::string, float> items;
    Customer customer;
    float cartTotal = 0.0f;
    std::vector<CartItem> cartItems;
    CheckoutService checkoutService;
};

class Product {
public:
    Product(const std::string& id, const std::string& name, float price);
    std::string getId() const;
    std::string getName() const;
    float getPrice() const;
private:
    std::string id;
    std::string name;
    float price;
};

class CartItem{
public:
    CartItem(const Product& product, int quantity);
private:
    Product product;
    int quantity;
};

class Order {
public:
    Order(const Cart& cart, PaymentInterface& paymentInterface);
private:
    std::string orderId;
    Cart cart;
    PaymentInterface& paymentInterface;
};

class CheckoutService {
public:
    CheckoutService(Order& order, PaymentInterface& paymentMethod);
    void changePaymentMethod(PaymentInterface& newPaymentMethod);
    void applyDiscount(int discountId);
    void calculateTotal();
    void processPayment();
private:
    Order& order;
    PaymentInterface& paymentMethod;
    int discountId;
};

class Customer {
public:
    Customer(const std::string& id, const std::string& name, CustomerType type);
    std::string getId() const;
    std::string getName() const;
    CustomerType getType() const;
    PaymentMethod getLastPaymentMethod() const;
private:
    std::string id;
    std::string name;
    CustomerType type;
    PaymentMethod lastPaymentMethod;
};