module spi_peripheral (
    input  wire clk,           
    input  wire rst_n,     
    input  wire spi_clk,   
    input  wire spi_cs_n,  
    input  wire spi_mosi,  

    output reg  [7:0] data_out,       
    output reg data_valid 
);

    /* synchronizers*/
    reg [1:0] sck_r, cs_r, mosi_r;

    always @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            sck_r <= 2'b00;
            cs_r <= 2'b11;   
            mosi_r <= 2'b00;
        end else begin
            sck_r <= {sck_r[0], spi_clk};
            cs_r <= {cs_r[0], spi_cs_n};
            mosi_r <= {mosi_r[0], spi_mosi};
        end
    end
    /* to get rising the rising edge btw*/
    wire sck_rise = (sck_r == 2'b01);   
    wire cs_n = cs_r[1];
    wire mosi = mosi_r[1];

    /* register and counter */
    reg [2:0] bit_cnt;
    reg [6:0] shift_reg;   

    always @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            bit_cnt <= 3'd0;
            shift_reg <= 7'd0;
            data_out <= 8'd0;
            data_valid <= 1'b0;
        end else begin
            data_valid <= 1'b0;     
            if (cs_n) begin
                bit_cnt <= 3'd0;
            end else if (sck_rise) begin

                shift_reg <= {shift_reg[5:0], mosi};
                if (bit_cnt == 3'd7) begin
                    bit_cnt    <= 3'd0;
                    data_out   <= {shift_reg, mosi};   
                    data_valid <= 1'b1;
                end else begin
                    bit_cnt <= bit_cnt + 1'b1;
                end
            end
        end
    end

endmodule
