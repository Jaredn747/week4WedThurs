`include "src/spi_peripheral.sv"

module top (
    // all the inputs
    input  wire clk,        

    input  wire spi_clk,
    input  wire spi_cs_n,
    input  wire spi_mosi,

    // outputs

    output wire led0,
    output wire led1,
    output wire led2,
    output wire led3,

    output wire led_r,
    output wire led_g,
    output wire led_b
);
    // Wait a bit before starting
    reg [16:0] rst_cnt = 17'd0;
    wire rst_n  = rst_cnt[16];

    always @(posedge clk)
        if (!rst_n) rst_cnt <= rst_cnt + 1'b1;


    wire [7:0] spi_data;
    wire spi_valid;

    spi_peripheral u_spi (
        .clk (clk),
        .rst_n (rst_n),
        .spi_clk (spi_clk),
        .spi_cs_n (spi_cs_n),
        .spi_mosi (spi_mosi),
        .data_out (spi_data),
        .data_valid(spi_valid)
    );

    reg [3:0] led_reg;

    always @(posedge clk or negedge rst_n) begin
        if (!rst_n)
            led_reg <= 4'd0;
        else if (spi_valid)
            led_reg <= spi_data[3:0];   
    end


    // Connect LED register to outputs
    assign led0 = led_reg[0];
    assign led1 = led_reg[1];
    assign led2 = led_reg[2];
    assign led3 = led_reg[3];

    // RGB LEDs turned off

    assign led_r = 1'b1;
    assign led_g = 1'b1;
    assign led_b = 1'b1;

endmodule
