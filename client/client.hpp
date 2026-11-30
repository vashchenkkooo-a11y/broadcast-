#pragma once
#include <boost/asio.hpp>
#include "../Kalyna/kalyna_cipher.hpp"
#include <deque>

using boost::asio::ip::tcp;
class client
{
public:
    client(boost::asio::io_context &io_context);
    void write(const std::string &request);
    void connect(tcp::resolver::results_type &endpoints);

private:
    tcp::socket socket_;
    void handle_write(const boost::system::error_code &error, size_t bytes_transferred);
    void read();
    void handle_read(const boost::system::error_code &error,
                     std::size_t bytes_transferred);
    void handle_connect(const boost::system::error_code &error);
    void reconnect();
    void handle_reconnect(const boost::system::error_code& ec);
    Kalyna cipher_;
    std::array<char, 512> buf_;
    boost::asio::io_context& io_context_;  
    boost::asio::steady_timer reconnect_timer_; 
    tcp::resolver::results_type endpoints_;
    std::deque<std::string> outbox_;
    void do_send();
};
