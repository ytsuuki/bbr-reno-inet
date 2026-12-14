//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU Lesser General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
// 
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU Lesser General Public License for more details.
// 
// You should have received a copy of the GNU Lesser General Public License
// along with this program.  If not, see http://www.gnu.org/licenses/.
// 

package tcpgoodputapplications.applications.tcpapp;

import inet.applications.tcpapp.TcpSinkAppThread;
//
// Thread for TcpSinkApp that allows to calculate point goodput observed by the application. Every thrMeasurementInterval,
// TcpThroughputSinkAppThread calculated the achieved throughput in that interval and records it in ReceiverSideThroughput.
simple TcpGoodputSinkAppThread extends TcpSinkAppThread
{
    parameters:
    @class(TcpGoodputSinkAppThread);
    double goodputInterval @unit(s) = default(0.1s);
    
    // Link capacity used to express the measured goodput as a fraction.
    double linkCapacity @unit(bps) = default(10Mbps);

    // Start of the analysis window. Negative means "from the connection
    // start"; set it to e.g. 800s on a 1000 s run to analyse only the final
    // 200 s, as the paper does.
    double analysisStart @unit(s) = default(-1s);

    @signal[goodput];
    @statistic[goodput](source=goodput;unit=bps; record=vector,mean,last);

    // Cumulative goodput divided by linkCapacity since the connection opened.
    // Its final value (linkFraction:last) is exactly the quantity plotted on the
    // y axis of the paper's figure, so it can be read straight from the result
    // file instead of being recomputed. Do not use :mean here -- averaging the
    // running average weights the start-up phase too heavily.
    @signal[linkFraction];
    @statistic[linkFraction](source=linkFraction; record=vector,last);
}
