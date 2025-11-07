import React, { useEffect, useState } from "react";
import { useAppContext } from "../../context/AppContext";
import { assets } from "../../assets/assets";
import toast from "react-hot-toast";

const statusColors = {
  Pending: "bg-yellow-100 text-yellow-800",
  Processing: "bg-blue-100 text-blue-800",
  Shipped: "bg-indigo-100 text-indigo-800",
  Delivered: "bg-green-100 text-green-800",
  Cancelled: "bg-red-100 text-red-800",
};

const Orders = () => {
  const { currency, axios } = useAppContext();
  const [orders, setOrders] = useState([]);
  const [loading, setLoading] = useState(false);
  const [updatingId, setUpdatingId] = useState(null);

  const fetchOrders = async () => {
    try {
      setLoading(true);
      const { data } = await axios.get("/api/order/seller");
      if (data.success) {
        setOrders(data.orders || []);
      } else {
        toast.error(data.message || "Failed to fetch orders");
      }
    } catch (error) {
      toast.error(error.message);
    } finally {
      setLoading(false);
    }
  };

  const handleStatusChange = async (orderId, newStatus) => {
    try {
      setUpdatingId(orderId);
      const { data } = await axios.put(
        `/api/order/seller/order/${orderId}/status`,
        { status: newStatus }
      );

      if (data.success) {
        toast.success("Order status updated");
        fetchOrders(); // Refresh list
      } else {
        toast.error(data.message || "Failed to update status");
      }
    } catch (error) {
      toast.error(error.message);
    } finally {
      setUpdatingId(null);
    }
  };

  useEffect(() => {
    fetchOrders();
  }, []);

  return (
    <div className="no-scrollbar flex-1 h-[95vh] overflow-y-scroll bg-gray-50">
      <div className="md:p-10 p-4 space-y-6">
        <h2 className="text-2xl font-semibold text-gray-800">📦 Seller Orders</h2>

        {loading && (
          <p className="text-gray-500 animate-pulse">Loading orders...</p>
        )}

        {!loading && orders.length === 0 && (
          <div className="flex flex-col items-center text-gray-500 mt-10">
            <img
              src={assets.box_icon}
              alt="No orders"
              className="w-16 h-16 opacity-60 mb-2"
            />
            <p>No orders found yet.</p>
          </div>
        )}

        {orders.map((order) => (
          <div
            key={order._id}
            className="flex flex-col md:flex-row md:items-center justify-between gap-5 bg-white p-5 rounded-xl shadow-sm border border-gray-200 hover:shadow-md transition"
          >
            {/* Product Section */}
            <div className="flex gap-5 items-start max-w-80">
              <img
                className="w-12 h-12 object-cover"
                src={assets.box_icon}
                alt="boxIcon"
              />
              <div>
                {order?.items?.map((item, idx) => (
                  <div key={idx} className="flex flex-col">
                    <p className="font-medium text-gray-800">
                      {item?.product?.name || "Unknown Product"}{" "}
                      <span className="text-primary font-semibold">
                        × {item?.quantity}
                      </span>
                    </p>
                  </div>
                ))}
              </div>
            </div>

            {/* Address */}
            <div className="text-sm text-gray-600 w-52">
              <p className="font-semibold text-gray-800">
                {order?.address?.firstName || ""} {order?.address?.lastName || ""}
              </p>
              <p>
                {order?.address?.street}, {order?.address?.city},{" "}
                {order?.address?.state} - {order?.address?.zipcode}
              </p>
              <p>{order?.address?.country}</p>
              <p className="text-gray-500 mt-1">
                📞 {order?.address?.phone || ""}
              </p>
            </div>

            {/* Payment Info */}
            <div className="flex flex-col text-sm text-gray-600">
              <p>
                <span className="font-medium text-gray-800">Method:</span>{" "}
                {order?.paymentType || "N/A"}
              </p>
              <p>
                <span className="font-medium text-gray-800">Date:</span>{" "}
                {order?.createdAt
                  ? new Date(order.createdAt).toLocaleString()
                  : "N/A"}
              </p>
              <p>
                <span className="font-medium text-gray-800">Payment:</span>{" "}
                {order?.isPaid ? "✅ Paid" : "⏳ Pending"}
              </p>
            </div>

            {/* Amount */}
            <p className="font-semibold text-lg text-gray-800">
              {currency}
              {order?.amount?.toFixed(2)}
            </p>

            {/* Status + Update */}
            <div className="flex flex-col gap-2 items-start">
              <span
                className={`px-3 py-1 rounded-full text-sm font-semibold ${
                  statusColors[order.status] || "bg-gray-100 text-gray-800"
                }`}
              >
                {order.status || "Pending"}
              </span>

              <select
                className="border text-sm border-gray-300 rounded-md px-2 py-1 outline-none focus:ring-2 focus:ring-primary"
                defaultValue={order.status || "Pending"}
                onChange={(e) =>
                  handleStatusChange(order._id, e.target.value)
                }
                disabled={updatingId === order._id}
              >
                <option>Pending</option>
                <option>Processing</option>
                <option>Shipped</option>
                <option>Delivered</option>
                <option>Cancelled</option>
              </select>

              {updatingId === order._id && (
                <p className="text-xs text-gray-500 animate-pulse">Updating...</p>
              )}
            </div>
          </div>
        ))}
      </div>
    </div>
  );
};

export default Orders;
